#pragma once
#include "suffix_array.h"
#include "suffix_automaton.h"

namespace cplib {

// Both methods accept lowercase strings of length at most 100,000.
inline long long substring_similarity(const std::string& text) {
    SuffixAutomaton sam(text);
    long long answer = 0;
    for (std::size_t v = 1; v < sam.st.size(); ++v) {
        const auto& state = sam.st[v];
        int lengths = state.len - sam.st[state.link].len;
        answer += state.cnt * state.cnt * lengths;
    }
    return answer;
}

inline long long substring_similarity_lcp(const std::string& text) {
    auto sa = suffix_array(text);
    auto edges = lcp_array(text, sa);
    struct Group {
        int minimum;
        int starts;
    };

    std::vector<Group> stack;
    long long ending = 0, allPairs = 0;
    for (int edge : edges) {
        int starts = 1;
        while (!stack.empty() && stack.back().minimum >= edge) {
            Group previous = stack.back();
            stack.pop_back();
            ending -= 1LL * previous.minimum * previous.starts;
            starts += previous.starts;
        }
        stack.push_back({edge, starts});
        ending += 1LL * edge * starts;
        allPairs += ending;
    }
    long long n = text.size();
    return n * (n + 1) / 2 + 2 * allPairs;
}

}  // namespace cplib
