#pragma once

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace course_ref {

namespace detail {

using Wide = __int128;
using MatchState = std::pair<Wide, int>;

inline MatchState path_matching_probe(const std::vector<long long>& weights,
                                     long long penalty) {
    MatchState before{0, 0}, current{0, 0};
    for (long long w : weights) {
        MatchState take{before.first + w + penalty, before.second + 1};
        before = current;
        current = std::min(current, take);
    }
    return current;
}

inline long long supporting_path_penalty(const std::vector<long long>& weights,
                                         int k) {
    long long magnitude = 0;
    for (long long w : weights) magnitude = std::max(magnitude, w < 0 ? -w : w);
    long long bound = (static_cast<long long>(weights.size()) + 1) * magnitude + 1;
    if (k == (static_cast<int>(weights.size()) + 1) / 2) return -bound;

    long long lo = -bound, hi = bound;
    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (path_matching_probe(weights, mid).second <= k) hi = mid;
        else lo = mid;
    }
    return hi;
}

}  // namespace detail

// Edge i joins vertices i and i+1. At most 200,000 edges,
// |weights[i]| <= 10^9 and 0 <= k <= (weights.size()+1)/2.
inline long long exact_path_matching(const std::vector<long long>& weights, int k) {
    long long penalty = detail::supporting_path_penalty(weights, k);
    return static_cast<long long>(
        detail::path_matching_probe(weights, penalty).first - detail::Wide(penalty) * k);
}

// Same input contract. Returns a minimum-weight size-k matching.
inline std::vector<int> exact_path_matching_edges(const std::vector<long long>& weights,
                                                   int k) {
    using detail::Wide;
    struct Optimum {
        Wide value = 0;
        int smallest = 0;
        int largest = 0;

        bool contains(int count) const {
            return smallest <= count && count <= largest;
        }
    };

    long long penalty = detail::supporting_path_penalty(weights, k);
    int m = static_cast<int>(weights.size());
    std::vector<Optimum> suffix(m + 2);
    for (int i = m - 1; i >= 0; --i) {
        const auto& skip = suffix[i + 1];
        const auto& tail = suffix[i + 2];
        Wide take = tail.value + weights[i] + penalty;
        if (take < skip.value) {
            suffix[i] = {take, tail.smallest + 1, tail.largest + 1};
        } else if (take > skip.value) {
            suffix[i] = skip;
        } else {
            suffix[i] = {take, std::min(skip.smallest, tail.smallest + 1),
                               std::max(skip.largest, tail.largest + 1)};
        }
    }

    assert(suffix[0].contains(k));
    std::vector<int> edges;
    edges.reserve(k);
    for (int i = 0; i < m && k > 0;) {
        const auto& skip = suffix[i + 1];
        if (skip.value == suffix[i].value && skip.contains(k)) {
            ++i;
        } else {
            const auto& tail = suffix[i + 2];
            assert(tail.value + weights[i] + penalty == suffix[i].value);
            assert(tail.contains(k - 1));
            edges.push_back(i);
            i += 2;
            --k;
        }
    }
    assert(k == 0);
    return edges;
}

}  // namespace course_ref
