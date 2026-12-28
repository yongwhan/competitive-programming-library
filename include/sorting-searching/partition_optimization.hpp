// SPDX-License-Identifier: MIT
#ifndef CP_PARTITION_OPTIMIZATION_HPP
#define CP_PARTITION_OPTIMIZATION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>

#include "data-structures/sparse_table.hpp"

namespace cp {

inline std::int64_t isotonic_l1_cost(const std::vector<std::int64_t>& values) {
    std::priority_queue<std::int64_t> blocks;
    std::int64_t result = 0;
    for (auto value : values) {
        blocks.push(value);
        if (blocks.top() > value) {
            result += blocks.top() - value;
            blocks.pop();
            blocks.push(value);
        }
    }
    return result;
}

inline std::int64_t circular_redistribution_cost(
        const std::vector<std::int64_t>& have, const std::vector<std::int64_t>& want) {
    assert(have.size() == want.size());
    if (have.empty()) return 0;
    std::vector<std::int64_t> balances(have.size());
    std::int64_t surplus = 0;
    for (std::size_t i = 0; i < have.size(); ++i) {
        surplus += have[i] - want[i];
        balances[i] = surplus;
    }
    assert(surplus == 0);
    const auto median = balances.begin() + balances.size() / 2;
    std::nth_element(balances.begin(), median, balances.end());
    std::int64_t result = 0;
    for (auto balance : balances) result += balance < *median ? *median - balance : balance - *median;
    return result;
}

// Assign exactly programmers and artists people to their respective roles.
inline std::int64_t best_disjoint_role_assignment(
        std::vector<std::pair<std::int64_t, std::int64_t>> skills,
        std::size_t programmers, std::size_t artists) {
    const auto n = skills.size();
    assert(programmers + artists <= n);
    std::sort(skills.begin(), skills.end(), [](const auto& a, const auto& b) {
        return a.first - a.second > b.first - b.second;
    });
    std::vector<std::int64_t> suffix(n + 1);
    std::priority_queue<std::int64_t, std::vector<std::int64_t>, std::greater<std::int64_t>> chosen;
    std::int64_t sum = 0;
    for (auto i = n; i-- > 0;) {
        sum += skills[i].second;
        chosen.push(skills[i].second);
        if (chosen.size() > artists) {
            sum -= chosen.top();
            chosen.pop();
        }
        suffix[i] = sum;
    }
    chosen = {};
    sum = 0;
    auto best = std::numeric_limits<std::int64_t>::lowest();
    for (std::size_t i = 0; i <= n - artists; ++i) {
        if (chosen.size() == programmers) best = std::max(best, sum + suffix[i]);
        if (i == n - artists) break;
        sum += skills[i].first;
        chosen.push(skills[i].first);
        if (chosen.size() > programmers) {
            sum -= chosen.top();
            chosen.pop();
        }
    }
    return best;
}

inline std::int64_t minimum_stick_division_cost(const std::vector<std::int64_t>& lengths) {
    std::priority_queue<std::int64_t, std::vector<std::int64_t>, std::greater<std::int64_t>>
        pending(lengths.begin(), lengths.end());
    std::int64_t total = 0;
    while (pending.size() >= 2) {
        const auto a = pending.top();
        pending.pop();
        const auto b = pending.top();
        pending.pop();
        total += a + b;
        pending.push(a + b);
    }
    return total;
}

// Minimum diameter for each number of cuts from 1 to cuts.
inline std::vector<int> stick_partition_differences(const std::vector<int>& lengths, std::size_t cuts) {
    if (cuts == 0) return {};
    assert(!lengths.empty());
    const auto n = lengths.size();
    const auto min_original = *std::min_element(lengths.begin(), lengths.end());
    using Event = std::pair<int, std::size_t>;
    std::priority_queue<Event> upper, lower;
    std::vector<int> pieces(n, 1);
    for (std::size_t i = 0; i < n; ++i) {
        upper.emplace(lengths[i], i);
        if (lengths[i] > 1) lower.emplace(lengths[i] / 2, i);
    }
    // L allowed by capacity alone. A stick offers one new piece at each
    // successive floor(length/pieces) threshold.
    std::vector<int> capacity_lower(cuts + 1, min_original);
    for (std::size_t i = 1; i <= cuts; ++i) {
        assert(!lower.empty());
        const auto [value, id] = lower.top();
        lower.pop();
        capacity_lower[i] = std::min(min_original, value);
        if (++pieces[id] < lengths[id]) lower.emplace(lengths[id] / (pieces[id] + 1), id);
    }

    std::vector<std::size_t> required;
    std::vector<int> maximum, feasible_lower, widths;
    std::size_t used = 0;
    auto allowed_lower = min_original;
    while (used <= cuts) {
        const auto allowed_upper = upper.top().first;
        required.push_back(used);
        maximum.push_back(allowed_upper);
        feasible_lower.push_back(allowed_lower);
        widths.push_back(allowed_upper - allowed_lower);
        if (allowed_upper == 1) break;
        const auto next_upper = allowed_upper - 1;
        do {
            const auto [last_upper, id] = upper.top();
            upper.pop();
            const auto length = lengths[id];
            const int previous_parts = 1 + (length - 1) / last_upper;
            const int required_parts = 1 + (length - 1) / next_upper;
            used += required_parts - previous_parts;
            allowed_lower = std::min(allowed_lower, length / required_parts);
            upper.emplace(1 + (length - 1) / required_parts, id);
        } while (used <= cuts && upper.top().first == allowed_upper);
    }
    const SparseTable range_min(widths, [](int a, int b) { return std::min(a, b); });
    std::vector<int> answer;
    answer.reserve(cuts);
    for (std::size_t i = 1; i <= cuts; ++i) {
        const auto end = static_cast<std::size_t>(std::upper_bound(required.begin(), required.end(), i)
            - required.begin());
        const auto bound = capacity_lower[i];
        const auto first_small = static_cast<std::size_t>(
            std::partition_point(feasible_lower.begin(), feasible_lower.begin() + end,
                [bound](int value) { return value >= bound; }) - feasible_lower.begin());
        auto best = std::numeric_limits<int>::max();
        if (first_small != 0) best = maximum[first_small - 1] - bound;
        if (first_small < end) best = std::min(best, range_min.fold(first_small, end));
        answer.push_back(best);
    }
    return answer;
}

// After sorting, contract minimum-cost edges in the adjacent-gap path.
inline std::vector<std::int64_t> minimum_pairing_costs(std::vector<std::int64_t> values) {
    if (values.size() < 2) return {};
    std::sort(values.begin(), values.end());
    const auto n = values.size() - 1;
    using Entry = std::pair<std::int64_t, std::size_t>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> candidates;
    std::vector<std::size_t> left(n), right(n);
    std::vector<std::int64_t> weight(n);
    std::vector<bool> active(n, true);
    for (std::size_t i = 0; i < n; ++i) {
        left[i] = i == 0 ? n : i - 1;
        right[i] = i + 1;
        weight[i] = values[i + 1] - values[i];
        candidates.emplace(weight[i], i);
    }
    std::vector<std::int64_t> answer;
    std::int64_t cost = 0;
    for (std::size_t i = 0; i < values.size() / 2; ++i) {
        while (!active[candidates.top().second]) candidates.pop();
        const auto [chosen, edge] = candidates.top();
        candidates.pop();
        cost += chosen;
        answer.push_back(cost);
        const auto a = left[edge], b = right[edge];
        const auto next_left = a == n ? n : left[a];
        const auto next_right = b == n ? n : right[b];
        if (a != n) active[a] = false;
        if (b != n) active[b] = false;
        if (a != n && b != n) {
            left[edge] = next_left;
            right[edge] = next_right;
            if (next_left != n) right[next_left] = edge;
            if (next_right != n) left[next_right] = edge;
            weight[edge] = weight[a] + weight[b] - chosen;
            candidates.emplace(weight[edge], edge);
        } else {
            active[edge] = false;
            if (next_left != n) right[next_left] = next_right;
            if (next_right != n) left[next_right] = next_left;
        }
    }
    return answer;
}

}  // namespace cp
#endif
