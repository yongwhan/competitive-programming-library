// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

#include "graphs/bellman_ford.hpp"
#include "graphs/bipartite_coloring.hpp"
#include "graphs/dag_shortest_paths.hpp"
#include "graphs/floyd_warshall.hpp"
#include "graphs/unweighted_graph.hpp"

void test_multi_source_distances() {
    const cp::AdjacencyList graph{{1}, {2}, {3}, {}, {3}, {}};
    const auto nearest = cp::multi_source_breadth_first_distances(graph, {0, 4, 0});
    assert(nearest[0] == 0 && nearest[2] == 2 && nearest[3] == 1 && !nearest[5]);
    const auto none = cp::multi_source_breadth_first_distances(graph, {});
    for (const auto& distance : none) {
        assert(!distance);
    }
}

void test_dag_shortest_paths() {
    const std::vector<std::vector<cp::DagEdge>> graph{
        {{1, 5}, {2, 3}}, {}, {{1, -7}}, {}, {{0, -9}},
    };
    const auto distance = cp::dag_shortest_paths(graph, 0);
    assert(distance && (*distance)[0] == 0 && (*distance)[1] == -4 && !(*distance)[4]);
    assert(!cp::dag_shortest_paths({{}, {{1, 0}}}, 0));
    bool overflow = false;
    try {
        cp::dag_shortest_paths({{{1, std::numeric_limits<std::int64_t>::min()}}, {{2, -1}}, {}}, 0);
    } catch (const std::overflow_error&) {
        overflow = true;
    }
    assert(overflow);
}

void test_difference_constraints() {
    const auto solution = cp::difference_constraints(4, {{0, 1, -4}, {1, 2, -2}, {2, 0, 6}});
    assert(solution && (*solution == std::vector<std::int64_t>{0, -4, -6, 0}));
    assert(!cp::difference_constraints(4, {{1, 2, -4}, {2, 1, 3}}));
    assert(cp::difference_constraints(0, {})->empty());
}

void test_floyd_warshall() {
    const auto empty = cp::floyd_warshall(0, {});
    assert(empty.distance.empty() && empty.negative_infinite.empty());

    const auto linked_cycles = cp::floyd_warshall(
        7, {{0, 3, 0}, {3, 3, -1}, {3, 1, 0}, {1, 1, -1},
            {1, 5, 0}, {0, 4, 7}, {0, 4, 3}, {6, 6, -1}});
    assert(linked_cycles.negative_infinite[0][5] && !linked_cycles.distance[0][5]);
    assert(linked_cycles.distance[0][4] == 3 && !linked_cycles.negative_infinite[0][4]);
    assert(!linked_cycles.distance[0][6] && !linked_cycles.negative_infinite[0][6]);

    const auto high = std::numeric_limits<std::int64_t>::max();
    const auto low = std::numeric_limits<std::int64_t>::min();
    assert(cp::floyd_warshall(2, {{0, 1, high}}).distance[0][1] == high);
    assert(cp::floyd_warshall(2, {{0, 1, low}}).distance[0][1] == low);
    for (const auto limit : {low, high}) {
        bool overflow = false;
        try {
            cp::floyd_warshall(3, {{0, 1, limit}, {1, 2, limit < 0 ? -1 : 1}});
        } catch (const std::overflow_error&) {
            overflow = true;
        }
        assert(overflow);
    }

    std::mt19937 rng(93817);
    for (int trial = 0; trial < 600; ++trial) {
        const std::size_t count = 1 + rng() % 9;
        std::vector<cp::BellmanFordEdge> edges;
        for (std::size_t from = 0; from < count; ++from) {
            for (std::size_t to = 0; to < count; ++to) {
                if (rng() % 4 == 0) {
                    edges.push_back({from, to, static_cast<std::int64_t>(rng() % 21) - 10});
                }
            }
        }
        const auto all = cp::floyd_warshall(count, edges);
        for (std::size_t source = 0; source < count; ++source) {
            const auto one = cp::bellman_ford(count, edges, source);
            assert(all.distance[source] == one.distance);
            assert(all.negative_infinite[source] == one.negative_infinite);
        }
    }
}

void test_bipartite_coloring() {
    const auto empty = cp::bipartite_coloring({});
    assert(empty && empty->empty());
    assert(!cp::bipartite_coloring({{0}}));
    assert(cp::bipartite_coloring({{1, 1}, {0, 0}}));

    // Exhaust all undirected graphs on five vertices and compare with all two-colorings.
    constexpr std::size_t count = 5;
    std::vector<std::pair<std::size_t, std::size_t>> pairs;
    for (std::size_t a = 0; a < count; ++a) {
        for (std::size_t b = a + 1; b < count; ++b) {
            pairs.emplace_back(a, b);
        }
    }
    for (std::size_t mask = 0; mask < (std::size_t{1} << pairs.size()); ++mask) {
        cp::AdjacencyList graph(count);
        for (std::size_t i = 0; i < pairs.size(); ++i) {
            if ((mask >> i) & 1) {
                const auto [a, b] = pairs[i];
                graph[a].push_back(b);
                graph[b].push_back(a);
            }
        }
        bool feasible = false;
        for (std::size_t coloring = 0; coloring < (std::size_t{1} << count); ++coloring) {
            bool valid = true;
            for (std::size_t i = 0; i < pairs.size(); ++i) {
                const auto [a, b] = pairs[i];
                if (((mask >> i) & 1) && (((coloring >> a) ^ (coloring >> b)) & 1) == 0) {
                    valid = false;
                    break;
                }
            }
            feasible |= valid;
        }
        const auto colors = cp::bipartite_coloring(graph);
        assert(colors.has_value() == feasible);
        if (colors) {
            for (std::size_t a = 0; a < graph.size(); ++a) {
                assert((*colors)[a] == 0 || (*colors)[a] == 1);
                for (const auto b : graph[a]) {
                    assert((*colors)[a] != (*colors)[b]);
                }
            }
        }
    }
}

int main() {
    test_multi_source_distances();
    test_dag_shortest_paths();
    test_difference_constraints();
    test_floyd_warshall();
    test_bipartite_coloring();
}
