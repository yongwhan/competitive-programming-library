// SPDX-License-Identifier: MIT
#ifndef CP_PERMUTATION_TOOLS_HPP
#define CP_PERMUTATION_TOOLS_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"
#include "dynamic-programming/longest_increasing_subsequence.hpp"

namespace cp {

inline std::size_t bubble_sort_rounds(const std::vector<int>& values) {
    std::vector<std::size_t> order(values.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) {
        return values[a] != values[b] ? values[a] < values[b] : a < b;
    });
    std::size_t result = 0;
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (order[i] > i) result = std::max(result, order[i] - i);
    }
    return result;
}

inline std::vector<int> after_bubble_sort_rounds(const std::vector<int>& values, std::size_t rounds) {
    const auto n = values.size();
    rounds = std::min(rounds, n);
    std::priority_queue<int, std::vector<int>, std::greater<int>> active;
    std::vector<int> result;
    result.reserve(n);
    for (auto value : values) {
        active.push(value);
        if (active.size() > rounds) {
            result.push_back(active.top());
            active.pop();
        }
    }
    while (!active.empty()) {
        result.push_back(active.top());
        active.pop();
    }
    return result;
}

// Lexicographically first permutation of 1..n without consecutive neighbors.
inline std::optional<std::vector<int>> lexicographic_beautiful_permutation(int n) {
    const auto compatible = [](int a, int b) { return a == 0 || a > b + 1 || b > a + 1; };
    std::vector<int> next(n + 2), answer;
    std::iota(next.begin(), next.end(), 1);
    answer.reserve(n);
    int last = 0;
    // With at least six vertices, at most two non-neighbors per vertex
    // leaves a Hamiltonian cycle by Dirac's theorem. Any first vertex works.
    for (int remaining = n; remaining >= 6; --remaining) {
        int previous = 0, v = next[previous];
        while (!compatible(last, v)) {
            previous = v;
            v = next[v];
        }
        next[previous] = next[v];
        answer.push_back(v);
        last = v;
    }
    std::vector<int> tail;
    for (int v = next[0]; v <= n; v = next[v]) tail.push_back(v);
    do {
        auto previous = last;
        bool valid = true;
        for (auto value : tail) {
            if (!compatible(previous, value)) {
                valid = false;
                break;
            }
            previous = value;
        }
        if (valid) {
            answer.insert(answer.end(), tail.begin(), tail.end());
            return answer;
        }
    } while (std::next_permutation(tail.begin(), tail.end()));
    return std::nullopt;
}

// Minimum adjacent swaps into an increasing-then-decreasing arrangement of distinct values.
inline std::int64_t pyramid_array_swap_count(const std::vector<int>& values) {
    const auto n = values.size();
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) { return values[a] > values[b]; });
    FenwickTree larger(n);
    std::int64_t result = 0, active = 0;
    for (auto i : order) {
        const auto left = larger.prefix_sum(i);
        result += std::min(left, active - left);
        larger.add(i, 1);
        ++active;
    }
    return result;
}

// Values are zero-based permutations of consecutive integers, possibly of different sizes.
inline std::vector<std::size_t> permutation_common_subsequence(
        const std::vector<std::size_t>& first, const std::vector<std::size_t>& second) {
    std::vector<std::size_t> position(second.size()), filtered;
    for (std::size_t i = 0; i < second.size(); ++i) position[second[i]] = i;
    for (auto v : first) if (v < second.size()) filtered.push_back(position[v]);
    std::vector<std::size_t> result;
    for (auto i : longest_increasing_subsequence(filtered)) result.push_back(second[filtered[i]]);
    return result;
}

// Minimum moves using adjacent swaps, swaps, arbitrary relocations, and front moves.
inline std::array<std::int64_t, 4> permutation_sorting_costs(const std::vector<std::size_t>& values) {
    const auto n = values.size();
    FenwickTree seen(n);
    std::vector<bool> visited(n);
    std::int64_t inversions = 0;
    std::size_t cycles = 0, suffix = n;
    for (std::size_t i = 0; i < n; ++i) {
        inversions += static_cast<std::int64_t>(i) - seen.prefix_sum(values[i]);
        seen.add(values[i], 1);
        if (!visited[i]) {
            ++cycles;
            for (auto at = i; !visited[at]; at = values[at]) visited[at] = true;
        }
        if (suffix != 0 && values[n - 1 - i] == suffix - 1) --suffix;
    }
    return {inversions, static_cast<std::int64_t>(n - cycles),
        static_cast<std::int64_t>(n - longest_increasing_subsequence(values).size()),
        static_cast<std::int64_t>(suffix)};
}

}  // namespace cp
#endif
