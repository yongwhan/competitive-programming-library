// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "graphs/advanced_unweighted.hpp"
#include "graphs/connectivity_augmentation.hpp"
#include "graphs/edge_orientation.hpp"
#include "graphs/exact_coloring.hpp"
#include "graphs/mst_edge_queries.hpp"
#include "graphs/route_connectivity.hpp"
#include "trees/marked_tree_queries.hpp"
#include "trees/tree_isomorphism.hpp"
#include "trees/tree_reconstruction.hpp"

void test_advanced_unweighted() {
    const cp::AdjacencyList line{{1}, {0, 2}, {1, 3}, {2}, {}};
    assert((cp::distances_to_other_sources(line, {0, 3}) == std::vector<int>{3, 1, 1, 3, -1}));
    assert(cp::undirected_girth(line) == -1);
    assert(cp::undirected_girth({{1, 2}, {0, 2}, {0, 1}}) == 3);
    assert((cp::exact_length_walks(line, {{0, 3, 3}, {0, 3, 4}, {4, 4, 2}, {4, 4, 0}})
            == std::vector<bool>{true, false, false, true}));
    assert((cp::earliest_vertex_topological_order({{}, {}, {0}}) == std::vector<std::size_t>{2, 0, 1}));
    assert(!cp::split_into_two_dag_paths({{}, {}, {}}));
    const auto paths = cp::split_into_two_dag_paths({{1, 3}, {}, {3}, {4}, {}});
    assert(paths && (*paths)[0].size() + (*paths)[1].size() == 5);
    assert(cp::split_into_two_dag_paths({{}, {}}));
}

void test_edge_orientation() {
    const std::vector<std::pair<std::size_t, std::size_t>> cycle{{0, 1}, {1, 2}, {2, 0}};
    const auto oriented = cp::strong_orientation(3, cycle);
    assert(oriented && oriented->size() == 3);
    assert(!cp::strong_orientation(4, cycle));
    assert(!cp::strong_orientation(3, {{0, 1}, {1, 2}}));
    assert(!cp::even_outdegree_orientation(3, cycle));
    const auto even = cp::even_outdegree_orientation(3, {{0, 1}, {1, 2}});
    assert(even && (*even)[0].first == 1 && (*even)[1].first == 1);
}

void test_connectivity_augmentation() {
    const cp::AdjacencyList graph{{3}, {3}, {4, 6}, {4, 5}, {}, {}, {}, {}};
    const auto edges = cp::strongly_connected_augmentation(graph);
    auto augmented = graph;
    for (const auto& [a, b] : edges) augmented[a].push_back(b);
    assert(edges.size() == 4 && cp::strongly_connected_components(augmented).count == 1);
    assert(cp::strongly_connected_augmentation({{1}, {0}}).empty());
    const cp::AdjacencyList star{{1, 2, 3}, {0}, {0}, {0}};
    assert(cp::bridge_free_tree_augmentation(star).size() == 2);
}

void test_exact_coloring() {
    const cp::AdjacencyList cycle{{1, 4}, {0, 2}, {1, 3}, {2, 4}, {0, 3}};
    const auto coloring = cp::minimum_graph_coloring(cycle);
    assert(coloring.count == 3);
    for (std::size_t v = 0; v < cycle.size(); ++v) {
        for (auto to : cycle[v]) assert(coloring.colors[v] != coloring.colors[to]);
    }
}

void test_mst_edge_queries() {
    const std::vector<cp::UndirectedWeightedEdge> edges{
        {0, 1, 1}, {1, 2, 1}, {0, 2, 1}, {2, 3, 2}, {0, 3, 9}
    };
    assert((cp::mst_candidate_edges(4, edges) == std::vector<bool>{true, true, true, true, false}));
    assert((cp::mst_edge_sets(4, edges, {{0, 1, 2}, {0, 3}, {4}, {}})
            == std::vector<bool>{false, true, false, true}));
    assert((cp::forced_mst_edge_costs(4, edges) == std::vector<std::int64_t>{4, 4, 4, 4, 11}));
}

void test_route_connectivity() {
    const cp::VertexAvoidance avoidance(5, {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}});
    assert(avoidance.reachable(0, 1, 2));
    assert(!avoidance.reachable(0, 4, 2));
    assert(!avoidance.reachable(0, 0, 0));
    assert((cp::unavoidable_route_vertices({{1, 2}, {3}, {3}, {}}, 0, 3)
            == std::vector<std::size_t>{0, 3}));
    assert(cp::minimum_reachability_connection_count({{1}, {0}, {3}, {}}) == 3);
}

void test_marked_tree_queries() {
    const cp::AdjacencyList tree{{1}, {0, 2, 3}, {1}, {1, 4}, {3, 5, 6}, {4}, {4}};
    const cp::VisitAnyMarkedTreeVertex any(tree, {6});
    assert(any.distance(0, 0) == 8);
    assert(any.distance(2, 5) == 6);
    const cp::VisitAllMarkedTreeVertices all(tree, {0, 2});
    assert(all.distance(5, 6) == 10);
    assert(all.distance(0, 2) == 2);
    assert(cp::maximum_separated_tree_vertices(tree, 1).size() == tree.size());
    assert(cp::maximum_separated_tree_vertices(tree, 7).size() == 1);
}

void test_tree_isomorphism() {
    const cp::AdjacencyList path{{1}, {0, 2}, {1, 3}, {2}}, relabeled{{1, 2}, {0}, {0, 3}, {2}};
    assert(cp::tree_isomorphic(path, relabeled));
    assert(!cp::rooted_tree_isomorphic(path, 0, relabeled, 0));
    assert(cp::rooted_tree_isomorphic(path, 0, relabeled, 1));
}

void test_tree_reconstruction() {
    assert((cp::decode_prufer({2, 2}) == std::vector<std::pair<std::size_t, std::size_t>>{
        {0, 2}, {1, 2}, {2, 3}
    }));
    assert((cp::binary_tree_postorder({1, 0, 2}, {0, 1, 2}) == std::vector<std::size_t>{0, 2, 1}));
}

int main() {
    test_advanced_unweighted();
    test_edge_orientation();
    test_connectivity_augmentation();
    test_exact_coloring();
    test_mst_edge_queries();
    test_route_connectivity();
    test_marked_tree_queries();
    test_tree_isomorphism();
    test_tree_reconstruction();
}
