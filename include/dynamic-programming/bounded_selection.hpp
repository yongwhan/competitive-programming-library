// SPDX-License-Identifier: MIT
#ifndef CP_DYNAMIC_PROGRAMMING_BOUNDED_SELECTION_HPP
#define CP_DYNAMIC_PROGRAMMING_BOUNDED_SELECTION_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "data-structures/disjoint_set.hpp"

namespace cp {
namespace bounded_selection_detail {

// Descending word order keeps the sources unchanged during the shift.
template<class Record>
void add_choice(std::vector<std::uint64_t>& bits, std::size_t shift, std::size_t limit, Record record) {
    const auto words = shift / 64;
    const auto offset = shift % 64;
    for (std::size_t i = bits.size(); i-- > words;) {
        auto shifted = bits[i - words] << offset;
        if (offset && i > words) shifted |= bits[i - words - 1] >> (64 - offset);
        record(i * 64, shifted & ~bits[i], limit);
        bits[i] |= shifted;
    }
}

}  // namespace bounded_selection_detail

// The returned string marks attainable group sizes 1 through n.
inline std::string component_group_sizes(
    std::size_t n, const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
    DisjointSet sets(n);
    for (const auto& [a, b] : edges) sets.unite(a, b);
    std::vector<std::size_t> counts(n + 1);
    for (std::size_t i = 0; i < n; ++i) {
        if (sets.find(i) == i) ++counts[sets.component_size(i)];
    }
    std::vector<std::uint64_t> bits(n / 64 + 1, 0);
    bits[0] = 1;
    const auto ignore = [](std::size_t, std::uint64_t, std::size_t) {};
    for (std::size_t size = 1; size <= n; ++size) {
        for (std::size_t chunk = 1; counts[size]; chunk *= 2) {
            const auto used = std::min(chunk, counts[size]);
            bounded_selection_detail::add_choice(bits, size * used, n, ignore);
            counts[size] -= used;
        }
    }
    std::string result(n, '0');
    for (std::size_t i = 1; i <= n; ++i) if (bits[i / 64] >> (i % 64) & 1) result[i - 1] = '1';
    return result;
}

// For positive inputs, returns n-1 value pairs to replace by their absolute difference.
inline std::optional<std::vector<std::pair<int, int>>> zero_difference_operations(const std::vector<int>& values) {
    const auto total = std::accumulate(values.begin(), values.end(), std::size_t{0});
    if (total % 2) return std::nullopt;
    const auto target = total / 2;
    std::vector<std::uint64_t> bits(target / 64 + 1, 0);
    bits[0] = 1;
    std::vector<std::size_t> parent(target + 1, values.size());
    for (std::size_t i = 0; i < values.size() && parent[target] == values.size(); ++i) {
        bounded_selection_detail::add_choice(bits, values[i], target,
            [&](std::size_t base, std::uint64_t fresh, std::size_t limit) {
                while (fresh) {
                    auto low = fresh & (0 - fresh);
                    unsigned offset = 0;
                    for (unsigned step = 32; step; step /= 2) {
                        if (low >> step) {
                            low >>= step;
                            offset += step;
                        }
                    }
                    if (base + offset <= limit) parent[base + offset] = i;
                    fresh &= fresh - 1;
                }
            });
    }
    if (parent[target] == values.size()) return std::nullopt;
    std::vector<bool> selected(values.size());
    for (auto sum = target; sum; sum -= values[parent[sum]]) selected[parent[sum]] = true;
    std::vector<int> sides[2];
    for (std::size_t i = 0; i < values.size(); ++i) sides[selected[i]].push_back(values[i]);
    std::vector<std::pair<int, int>> result;
    std::size_t zeros = 0;
    while (!sides[0].empty()) {
        const int a = sides[0].back(), b = sides[1].back();
        sides[0].pop_back();
        sides[1].pop_back();
        result.emplace_back(a, b);
        if (a > b) sides[0].push_back(a - b);
        else if (b > a) sides[1].push_back(b - a);
        else ++zeros;
    }
    while (zeros > 1) {
        result.emplace_back(0, 0);
        --zeros;
    }
    return result;
}

struct BoundedItem {
    std::size_t cost;
    std::int64_t value;
    std::size_t copies;
};

// Positive costs. Residue classes turn each bounded transition into a window maximum.
inline std::int64_t bounded_knapsack_value(std::size_t budget, const std::vector<BoundedItem>& items) {
    std::vector<std::int64_t> best(budget + 1);
    for (const auto& item : items) {
        if (item.cost > budget) continue;
        for (std::size_t r = 0; r < item.cost; ++r) {
            std::deque<std::pair<std::size_t, std::int64_t>> window;
            for (std::size_t j = 0, cost = r; cost <= budget; ++j, cost += item.cost) {
                const auto gain = static_cast<std::int64_t>(j) * item.value;
                const auto candidate = best[cost] - gain;
                while (!window.empty() && j - window.front().first > item.copies) window.pop_front();
                while (!window.empty() && window.back().second <= candidate) window.pop_back();
                window.emplace_back(j, candidate);
                best[cost] = window.front().second + gain;
            }
        }
    }
    return best[budget];
}

// Count partitions whose sum of group maxima minus minima is at most budget.
template<std::uint32_t Mod>
std::uint32_t bounded_group_spread_partitions(std::vector<int> values, std::size_t budget) {
    std::sort(values.begin(), values.end());
    const auto n = values.size();
    std::vector<std::vector<std::uint32_t>> dp(n / 2 + 2, std::vector<std::uint32_t>(budget + 1));
    auto next = dp;
    dp[0][0] = 1;
    for (std::size_t i = 0; i < n; ++i) {
        const auto available = std::min(i + 1, n - i - 1);
        for (std::size_t open = 0; open <= available; ++open) std::fill(next[open].begin(), next[open].end(), 0);
        const auto gap = i ? std::int64_t{values[i]} - values[i - 1] : 0;
        for (std::size_t open = 0; open <= std::min(i, n - i); ++open) {
            const auto shift = static_cast<std::size_t>(gap) * open;
            for (std::size_t used = shift; used <= budget; ++used) {
                const auto count = dp[open][used - shift];
                if (!count) continue;
                const auto add = [used, count, &next](std::size_t groups, std::size_t choices) {
                    auto& dest = next[groups][used];
                    dest = (dest + std::uint64_t{count} * choices) % Mod;
                };
                if (open <= available) add(open, open + 1);
                if (open < available) add(open + 1, 1);
                if (open && open - 1 <= available) add(open - 1, open);
            }
        }
        dp.swap(next);
    }
    return std::accumulate(dp[0].begin(), dp[0].end(), std::uint64_t{0}) % Mod;
}

}  // namespace cp
#endif
