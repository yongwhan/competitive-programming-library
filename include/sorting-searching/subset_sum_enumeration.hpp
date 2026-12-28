// SPDX-License-Identifier: MIT
#ifndef CP_SUBSET_SUM_ENUMERATION_HPP
#define CP_SUBSET_SUM_ENUMERATION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// Return the first k subset sums, with indexed multiplicity and the empty subset.
inline std::vector<std::int64_t> smallest_subset_sums(std::vector<std::int64_t> values, std::size_t k) {
    if (k == 0) return {};
    std::int64_t base = 0;
    for (auto& x : values) if (x < 0) {
        base += x;
        x = -x;
    }
    std::sort(values.begin(), values.end());
    std::vector<std::int64_t> answer{base};
    using Entry = std::pair<std::int64_t, std::size_t>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    if (!values.empty()) pending.emplace(base + values.front(), 0);
    while (answer.size() < k && !pending.empty()) {
        const auto [sum, last] = pending.top();
        pending.pop();
        answer.push_back(sum);
        if (last + 1 < values.size()) {
            pending.emplace(sum + values[last + 1], last + 1);
            pending.emplace(sum - values[last] + values[last + 1], last + 1);
        }
    }
    return answer;
}

// Same enumeration, restricted to subsets of exactly cardinality elements.
inline std::vector<std::int64_t> smallest_fixed_subset_sums(
        std::vector<std::int64_t> values, std::size_t cardinality, std::size_t k) {
    const auto n = values.size();
    assert(cardinality <= n);
    std::sort(values.begin(), values.end());
    std::int64_t base = 0;
    for (std::size_t i = 0; i < cardinality; ++i) base += values[i];
    struct Node { std::size_t index, tail; };
    struct State {
        std::int64_t sum;
        std::size_t prefix, first;
        bool operator>(const State& other) const { return sum > other.sum; }
    };
    // A state stores an initial consecutive run of selected indices and a
    // persistent list of the selected indices after the first gap.
    std::vector<Node> detached{{n, 0}};
    std::priority_queue<State, std::vector<State>, std::greater<State>> pending;
    pending.push({base, cardinality, 0});
    std::vector<std::int64_t> answer;
    while (!pending.empty() && answer.size() < k) {
        const auto [sum, prefix, first] = pending.top();
        pending.pop();
        answer.push_back(sum);
        if (prefix != 0 && prefix < n) {
            detached.push_back({prefix, first});
            pending.push({sum - values[prefix - 1] + values[prefix], prefix - 1, detached.size() - 1});
        }
        const auto [index, tail] = detached[first];
        if (index + 1 < detached[tail].index) {
            detached.push_back({index + 1, tail});
            pending.push({sum - values[index] + values[index + 1], prefix, detached.size() - 1});
        }
    }
    return answer;
}

namespace subset_sum_enumeration_detail {

struct MaskedSum {
    std::uint64_t sum;
    std::uint32_t mask;
    bool operator<(const MaskedSum& other) const { return sum < other.sum; }
};

inline std::vector<MaskedSum> sorted_sums(
        const std::vector<std::uint64_t>& values, std::size_t begin, std::size_t end) {
    std::vector<MaskedSum> sums{{0, 0}}, next;
    sums.reserve(std::size_t{1} << (end - begin));
    next.reserve(sums.capacity());
    for (auto i = begin; i < end; ++i) {
        next.clear();
        const auto increment = values[i];
        const auto bit = std::uint32_t{1} << (i - begin);
        std::size_t a = 0, b = 0;
        while (a < sums.size() || b < sums.size()) {
            if (b == sums.size() || (a < sums.size() && sums[a].sum <= sums[b].sum + increment)) {
                next.push_back(sums[a++]);
            } else {
                const auto& source = sums[b++];
                next.push_back({source.sum + increment, source.mask | bit});
            }
        }
        sums.swap(next);
    }
    return sums;
}

}  // namespace subset_sum_enumeration_detail

// Pigeonhole equal sums. Positive values, n <= 40, sum < 2^n - 1.
inline std::pair<std::uint64_t, std::uint64_t> equal_sum_disjoint_subset_masks(
        const std::vector<std::uint64_t>& values) {
    assert(values.size() <= 40);
    const auto middle = values.size() / 2;
    const auto left = subset_sum_enumeration_detail::sorted_sums(values, 0, middle);
    const auto right = subset_sum_enumeration_detail::sorted_sums(values, middle, values.size());
    const auto count_through = [&](std::uint64_t bound) {
        std::uint64_t count = 0;
        auto r = right.size();
        for (const auto& entry : left) {
            while (r != 0 && entry.sum + right[r - 1].sum > bound) --r;
            if (r == 0) break;
            count += r;
        }
        return count;
    };
    std::uint64_t low = 0, high = left.back().sum + right.back().sum, before = 0;
    assert(high + 1 < (std::uint64_t{1} << values.size()));
    while (low < high) {
        const auto mid = low + (high - low) / 2;
        const auto count = count_through(mid);
        if (count - before > mid - low + 1) high = mid;
        else {
            low = mid + 1;
            before = count;
        }
    }
    std::optional<std::uint64_t> found;
    auto r = right.size();
    for (const auto& entry : left) {
        while (r != 0 && entry.sum + right[r - 1].sum > low) --r;
        if (r == 0) break;
        for (auto i = r; i != 0 && entry.sum + right[i - 1].sum == low; --i) {
            const auto mask = std::uint64_t{entry.mask} | (std::uint64_t{right[i - 1].mask} << middle);
            if (found) return {*found & ~mask, mask & ~*found};
            found = mask;
        }
    }
    assert(false && "pigeonhole search must find a repeated sum");
    return {};
}

}  // namespace cp
#endif
