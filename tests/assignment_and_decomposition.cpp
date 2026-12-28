// SPDX-License-Identifier: MIT
#include "graphs/flow_decomposition.hpp"
#include "graphs/flow_network.hpp"
#include "graphs/assignment_matching.hpp"
#include "graphs/hungarian_assignment.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

std::int64_t check_assignment(const std::vector<std::vector<std::int64_t>>& costs,
                              const cp::HungarianAssignment& result) {
    assert(result.column_for_row.size() == costs.size());
    std::vector<bool> used(costs.front().size());
    std::int64_t amount = 0;
    for (std::size_t row = 0; row < costs.size(); ++row) {
        const auto column = result.column_for_row[row];
        assert(column < used.size() && !used[column]);
        used[column] = true;
        amount += costs[row][column];
    }
    assert(amount == result.cost);
    return amount;
}

void test_hungarian_assignment() {
    const std::vector<std::vector<long long>> costs{{-3, 4, 1}, {2, 6, -5}};
    const auto [cost, columns] = cp::assignment_matching(costs);
    assert(cost == -8 && (columns == std::vector<std::size_t>{0, 2}));

    const auto empty = cp::hungarian_assignment({});
    assert(empty.cost == 0 && empty.column_for_row.empty());
    constexpr auto low = std::numeric_limits<std::int64_t>::min();
    constexpr auto high = std::numeric_limits<std::int64_t>::max();
    assert(cp::hungarian_assignment({{low}}).cost == low);
    assert(cp::hungarian_assignment({{high}}).cost == high);

    for (const std::vector<std::vector<std::int64_t>>& costs :
         std::vector<std::vector<std::vector<std::int64_t>>>{{{1}, {2}}, {{1, 2}, {3}}}) {
        bool rejected = false;
        try {
            cp::hungarian_assignment(costs);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        assert(rejected);
    }
    bool overflow = false;
    try {
        cp::hungarian_assignment({{high, high}, {high, high}});
    } catch (const std::overflow_error&) {
        overflow = true;
    }
    assert(overflow);

    std::mt19937 rng(5341);
    for (std::size_t columns = 1; columns <= 7; ++columns) {
        for (std::size_t rows = 1; rows <= columns; ++rows) {
            for (int trial = 0; trial < 22; ++trial) {
                std::vector<std::vector<std::int64_t>> costs(rows, std::vector<std::int64_t>(columns));
                for (auto& row : costs) {
                    for (auto& value : row) {
                        value = static_cast<std::int64_t>(rng() % 41) - 20;
                    }
                }
                std::vector<std::size_t> order(columns);
                std::iota(order.begin(), order.end(), std::size_t{0});
                auto best = high;
                do {
                    std::int64_t value = 0;
                    for (std::size_t r = 0; r < rows; ++r) {
                        value += costs[r][order[r]];
                    }
                    best = std::min(best, value);
                } while (std::next_permutation(order.begin(), order.end()));
                assert(check_assignment(costs, cp::hungarian_assignment(costs)) == best);
            }
        }
    }
}

void test_hungarian_assignment_at_scale() {
    constexpr std::int64_t n = 500, base = -1'000'000'000;
    std::vector<std::vector<std::int64_t>> costs(n, std::vector<std::int64_t>(n));
    for (std::int64_t row = 0; row < n; ++row) {
        for (std::int64_t column = 0; column < n; ++column) {
            costs[row][column] = base + row + 2 * column;
        }
    }
    // Every permutation has the same known total. Ties exercise long alternating searches.
    const auto result = cp::hungarian_assignment(costs);
    assert(check_assignment(costs, result) == n * base + 3 * n * (n - 1) / 2);
}

void check_decomposition(std::size_t vertices, const std::vector<cp::FlowArc>& arcs,
                         std::size_t source, std::size_t sink, std::uint64_t expected_flow,
                         const cp::FlowDecomposition& result) {
    std::vector<std::uint64_t> remaining;
    for (const auto& arc : arcs) {
        remaining.push_back(arc.flow);
    }
    const auto consume = [&](const cp::FlowPiece& piece, std::size_t first, std::size_t last) {
        assert(piece.amount > 0 && !piece.arcs.empty());
        std::vector<bool> seen(vertices);
        auto current = first;
        for (const auto index : piece.arcs) {
            assert(index < arcs.size());
            const auto& arc = arcs[index];
            assert(arc.from == current && !seen[current] && remaining[index] >= piece.amount);
            seen[current] = true;
            remaining[index] -= piece.amount;
            current = arc.to;
        }
        assert(current == last);
    };

    std::uint64_t path_total = 0;
    for (const auto& path : result.paths) {
        consume(path, source, sink);
        path_total += path.amount;
    }
    for (const auto& cycle : result.cycles) {
        assert(!cycle.arcs.empty() && cycle.arcs.front() < arcs.size());
        const auto vertex = arcs[cycle.arcs.front()].from;
        consume(cycle, vertex, vertex);
    }
    assert(path_total == expected_flow);
    assert(std::all_of(remaining.begin(), remaining.end(), [](auto flow) { return flow == 0; }));
}

void test_flow_decomposition() {
    const std::vector<cp::FlowArc> arcs{{0, 1, 5}, {1, 3, 5}, {3, 0, 2}, {1, 1, 4},
                                      {0, 1, 1}, {1, 0, 1}, {2, 2, 7}, {0, 3, 0}};
    const auto result = cp::decompose_flow(4, arcs, 0, 3);
    assert(!result.paths.empty() && !result.cycles.empty());
    check_decomposition(4, arcs, 0, 3, 3, result);
    check_decomposition(2, {}, 0, 1, 0, cp::decompose_flow(2, {}, 0, 1));

    bool rejected = false;
    try {
        cp::decompose_flow(4, {{0, 1, 1}, {2, 3, 1}}, 0, 3);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);

    std::mt19937 rng(293);
    for (std::size_t n = 2; n <= 18; ++n) {
        for (int trial = 0; trial < 30; ++trial) {
            std::vector<cp::FlowArc> graph;
            std::uint64_t value = 0;
            for (int i = 0; i < 35; ++i) {
                const auto amount = 1 + rng() % 23;
                const bool path = i % 3 == 0;
                const auto first = path ? std::size_t{0} : rng() % n;
                const auto last = path ? n - 1 : first;
                auto at = first;
                const auto middle = rng() % 8;
                for (unsigned j = 0; j < middle; ++j) {
                    const auto next = rng() % n;
                    graph.push_back({at, next, amount});
                    at = next;
                }
                graph.push_back({at, last, amount});
                if (path) {
                    value += amount;
                }
            }
            std::shuffle(graph.begin(), graph.end(), rng);
            check_decomposition(n, graph, 0, n - 1, value, cp::decompose_flow(n, graph, 0, n - 1));
        }
    }

    cp::FlowNetwork network(6);
    network.add_arc(0, 1, 1);
    network.add_arc(0, 2, 1);
    const auto old_match = network.add_arc(1, 3, 1);
    const auto new_match = network.add_arc(1, 4, 1);
    network.add_arc(2, 3, 1);
    network.add_arc(3, 5, 1);
    network.add_arc(4, 5, 1);
    const auto antiparallel = network.add_arc(3, 1, 1);
    const auto self_loop = network.add_arc(1, 1, 5);
    assert(network.send(0, 5, 1) == 1 && network.flow_on(old_match) == 1);
    assert(network.send(0, 5) == 1 && network.flow_on(old_match) == 0);
    assert(network.flow_on(new_match) == 1 && network.flow_on(antiparallel) == 0);
    assert(network.flow_on(self_loop) == 0);
}

void test_flow_decomposition_at_scale() {
    constexpr std::size_t n = 500, edges = 1'000, sink = n - 1;
    std::vector<cp::FlowArc> graph;
    std::vector<cp::FlowNetwork::ArcHandle> handles;
    cp::FlowNetwork network(n);
    const auto add = [&](std::size_t u, std::size_t v) {
        graph.push_back({u, v, 0});
        handles.push_back(network.add_arc(u, v, 1));
    };
    for (std::size_t first : {std::size_t{1}, n / 2}) {
        const auto last = first + (n - 2) / 2 - 1;
        add(0, first);
        for (auto v = first; v < last; ++v) {
            add(v, v + 1);
        }
        add(last, sink);
    }
    for (std::size_t distance = 1; graph.size() < edges; ++distance) {
        for (std::size_t first : {std::size_t{1}, n / 2}) {
            const auto last = first + (n - 2) / 2 - 1;
            for (auto v = first + distance; v <= last && graph.size() < edges; ++v) {
                add(v, v - distance);
            }
        }
    }
    assert(graph.size() == edges && network.send(0, sink) == 2);
    for (std::size_t i = 0; i < graph.size(); ++i) {
        graph[i].flow = network.flow_on(handles[i]);
    }
    const auto result = cp::decompose_flow(n, graph, 0, sink);
    assert(result.cycles.empty() && result.paths.size() == 2);
    for (const auto& path : result.paths) {
        assert(path.amount == 1 && path.arcs.size() == n / 2);
    }
    check_decomposition(n, graph, 0, sink, 2, result);
}

int main() {
    test_hungarian_assignment();
    test_hungarian_assignment_at_scale();
    test_flow_decomposition();
    test_flow_decomposition_at_scale();
}
