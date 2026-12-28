// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

#include "graphs/bellman_ford.hpp"
#include "graphs/dag_shortest_paths.hpp"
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

int main() {
    test_multi_source_distances();
    test_dag_shortest_paths();
    test_difference_constraints();
}
