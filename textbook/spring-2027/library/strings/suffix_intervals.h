#pragma once
#include "suffix_array.h"

#include <deque>
#include <limits>

namespace cplib {

// Lowercase strings, including empty strings. Combined length with
// separators must be < 2^30, as required by the doubling implementation.
struct SuffixIntervals {
    std::vector<int> owner;
    std::vector<int> lcp;
    int sources;

    explicit SuffixIntervals(const std::vector<std::string>& words)
        : sources(static_cast<int>(words.size())) {
        std::string text;
        std::vector<int> sourceAt, remaining;
        for (int id = 0; id < sources; ++id) {
            int length = static_cast<int>(words[id].size());
            for (int i = 0; i < length; ++i) {
                text.push_back(words[id][i]);
                sourceAt.push_back(id);
                remaining.push_back(length - i);
            }
            text.push_back('\1');
            sourceAt.push_back(-1);
            remaining.push_back(0);
        }

        auto sa = suffix_array(text);
        owner.reserve(sa.size());
        for (int start : sa) owner.push_back(sourceAt[start]);
        lcp = lcp_array(text, sa);
        for (std::size_t i = 0; i < lcp.size(); ++i)
            lcp[i] = std::min({lcp[i], remaining[sa[i]], remaining[sa[i + 1]]});
    }

    // At least two source strings. Returns 0 when no nonempty match exists.
    int longest_in_all() const {
        std::vector<int> frequency(sources);
        std::deque<int> minima;
        int distinct = 0, left = 0, answer = 0;
        for (int right = 0; right < static_cast<int>(owner.size()); ++right) {
            if (right > 0) {
                int edge = right - 1;
                while (!minima.empty() && lcp[minima.back()] >= lcp[edge])
                    minima.pop_back();
                minima.push_back(edge);
            }
            int id = owner[right];
            if (id >= 0 && frequency[id]++ == 0) ++distinct;

            while (distinct == sources) {
                answer = std::max(answer, lcp[minima.front()]);
                if (minima.front() == left) minima.pop_front();
                id = owner[left++];
                if (id >= 0 && --frequency[id] == 0) --distinct;
            }
        }
        return answer;
    }

    // Exactly two sources. Returns -1 when no nonempty match exists.
    int shortest_unique_in_both() const {
        int answer = std::numeric_limits<int>::max();
        int edges = static_cast<int>(lcp.size());
        for (int i = 0; i < edges; ++i) {
            if (owner[i] < 0 || owner[i + 1] < 0 || owner[i] == owner[i + 1])
                continue;
            int before = i > 0 ? lcp[i - 1] : 0;
            int after = i + 1 < edges ? lcp[i + 1] : 0;
            int length = 1 + std::max(before, after);
            if (length <= lcp[i]) answer = std::min(answer, length);
        }
        return answer == std::numeric_limits<int>::max() ? -1 : answer;
    }
};

}  // namespace cplib
