// SPDX-License-Identifier: MIT
#ifndef CP_PERMUTATION_SORT_WITNESSES_HPP
#define CP_PERMUTATION_SORT_WITNESSES_HPP

#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

#include "data-structures/implicit_treap.hpp"
#include "data-structures/segment_tree.hpp"

namespace cp {

using IndexPairs = std::vector<std::pair<std::size_t, std::size_t>>;

// Each input is a zero-based permutation.
inline std::vector<IndexPairs> permutation_swap_rounds(const std::vector<std::size_t>& permutation) {
    std::vector<bool> seen(permutation.size());
    IndexPairs first, second;
    std::vector<std::size_t> cycle;
    for (std::size_t root = 0; root < permutation.size(); ++root) {
        if (seen[root]) continue;
        cycle.clear();
        for (auto at = root; !seen[at]; at = permutation[at]) {
            seen[at] = true;
            cycle.push_back(at);
        }
        const auto n = cycle.size();
        for (std::size_t i = 0; i < n; ++i) {
            const auto a = (n - i) % n, b = (n + 1 - i) % n;
            if (i < a) first.emplace_back(cycle[i], cycle[a]);
            if (i < b) second.emplace_back(cycle[i], cycle[b]);
        }
    }
    std::vector<IndexPairs> rounds;
    if (!first.empty()) rounds.push_back(std::move(first));
    if (!second.empty()) rounds.push_back(std::move(second));
    return rounds;
}

// Return half-open ranges whose successive reversals sort the permutation.
inline IndexPairs permutation_sort_reversals(const std::vector<std::size_t>& permutation) {
    const auto maximum = [](auto a, auto b) { return std::max(a, b); };
    ImplicitTreap<std::size_t, decltype(maximum)> sequence(permutation, 0, maximum);
    std::vector<decltype(sequence)::NodeHandle> nodes(permutation.size());
    for (std::size_t i = 0; i < permutation.size(); ++i) nodes[permutation[i]] = sequence.node_at(i);
    IndexPairs result;
    for (std::size_t i = 0; i < permutation.size(); ++i) {
        const auto position = *sequence.position(nodes[i]);
        if (position == i) continue;
        sequence.reverse(i, position + 1);
        result.emplace_back(i, position + 1);
    }
    return result;
}

// Return stack numbers 1 or 2 in input order, or an empty optional if impossible.
inline std::optional<std::vector<int>> two_stack_sort_assignment(const std::vector<std::size_t>& permutation) {
    const auto n = permutation.size(), events = 2 * n;
    using Time = std::size_t;
    std::vector<Time> starts(n), ends(n), by_start(events), by_end(events), positions(n);
    for (std::size_t i = 0; i < n; ++i) positions[permutation[i]] = i;
    Time clock = 0;
    std::size_t output = 0;
    for (std::size_t i = 0; i < n; ++i) {
        starts[i] = clock;
        by_start[clock++] = i;
        while (output < n && positions[output] <= i) {
            const auto index = positions[output++];
            ends[index] = clock;
            by_end[clock++] = index;
        }
    }
    std::vector<Time> latest_end(events, 0), earliest_start(events, events);
    for (std::size_t i = 0; i < n; ++i) {
        latest_end[starts[i]] = ends[i];
        earliest_start[ends[i]] = starts[i];
    }
    SegmentTree by_left(latest_end, Time{0}, [](auto a, auto b) { return std::max(a, b); });
    SegmentTree by_right(earliest_start, events, [](auto a, auto b) { return std::min(a, b); });
    std::vector<int> color(n);
    std::vector<std::size_t> pending;
    const auto enqueue = [&](std::size_t i, int next_color) {
        color[i] = next_color;
        by_left.set(starts[i], 0);
        by_right.set(ends[i], events);
        pending.push_back(i);
    };
    for (std::size_t first = 0; first < n; ++first) {
        if (color[first] != 0) continue;
        pending.clear();
        enqueue(first, 1);
        for (std::size_t index = 0; index < pending.size(); ++index) {
            const auto v = pending[index];
            const auto l = starts[v], r = ends[v];
            // Crossings are l < L < r < R or L < l < R < r.
            for (;;) {
                const auto start = by_left.max_right(l + 1, [r](auto value) { return value <= r; });
                if (start >= r) break;
                enqueue(by_start[start], 3 - color[v]);
            }
            for (;;) {
                const auto end = by_right.max_right(l + 1, [l](auto value) { return value >= l; });
                if (end >= r) break;
                enqueue(by_end[end], 3 - color[v]);
            }
        }
    }
    // Search trees only find uncolored neighbors. Replay to reject any
    // incompatible edge between vertices already colored in the same component.
    std::vector<std::size_t> stacks[2];
    output = 0;
    for (std::size_t i = 0; i < n; ++i) {
        stacks[color[i] - 1].push_back(permutation[i]);
        while (output < n) {
            auto& stack = stacks[color[positions[output]] - 1];
            if (stack.empty() || stack.back() != output) break;
            stack.pop_back();
            ++output;
        }
    }
    if (output != n) return std::nullopt;
    return color;
}

}  // namespace cp
#endif
