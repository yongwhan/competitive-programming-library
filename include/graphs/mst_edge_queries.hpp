// SPDX-License-Identifier: MIT
#ifndef CP_MST_EDGE_QUERIES_HPP
#define CP_MST_EDGE_QUERIES_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <tuple>
#include <vector>

#include "data-structures/rollback_disjoint_set.hpp"
#include "data-structures/sparse_table.hpp"
#include "graphs/minimum_spanning_forest.hpp"
#include "trees/heavy_path_layout.hpp"

namespace cp {

// For each edge set, determine whether an MST can include all its edges.
// The graph is connected and edge indices must be valid and distinct in a set.
inline std::vector<bool> mst_edge_sets(
        std::size_t n, const std::vector<UndirectedWeightedEdge>& edges,
        const std::vector<std::vector<std::size_t>>& sets) {
    using Event = std::tuple<std::int64_t, std::size_t, std::size_t>;
    std::vector<Event> events;
    for (std::size_t query = 0; query < sets.size(); ++query) {
        for (auto edge : sets[query]) events.emplace_back(edges[edge].weight, query, edge);
    }
    for (std::size_t edge = 0; edge < edges.size(); ++edge) {
        events.emplace_back(edges[edge].weight, sets.size(), edge);
    }
    std::sort(events.begin(), events.end());
    RollbackDisjointSet forest(n);
    std::vector<bool> answer(sets.size(), true);
    for (std::size_t i = 0; i < events.size();) {
        const auto [weight, query, first] = events[i];
        (void)first;
        const auto checkpoint = forest.snapshot();
        do {
            const auto& edge = edges[std::get<2>(events[i])];
            if (!forest.unite(edge.first, edge.second) && query < sets.size()) answer[query] = false;
            ++i;
        } while (i < events.size() && std::get<0>(events[i]) == weight && std::get<1>(events[i]) == query);
        if (query < sets.size()) forest.rollback(checkpoint);
    }
    return answer;
}

inline std::vector<bool> mst_candidate_edges(
        std::size_t n, const std::vector<UndirectedWeightedEdge>& edges) {
    std::vector<std::size_t> order(edges.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) { return edges[a].weight < edges[b].weight; });
    DisjointSet forest(n);
    std::vector<bool> answer(edges.size());
    for (std::size_t i = 0; i < order.size();) {
        auto end = i;
        do {
            const auto id = order[end++];
            answer[id] = !forest.connected(edges[id].first, edges[id].second);
        } while (end < order.size() && edges[order[end]].weight == edges[order[i]].weight);
        while (i < end) {
            const auto& edge = edges[order[i++]];
            forest.unite(edge.first, edge.second);
        }
    }
    return answer;
}

// Minimum spanning tree weight when each individual edge is required.
inline std::vector<std::int64_t> forced_mst_edge_costs(
        std::size_t n, const std::vector<UndirectedWeightedEdge>& edges) {
    const auto mst = minimum_spanning_forest(n, edges);
    assert(mst.components == 1);
    std::vector<std::vector<std::size_t>> tree(n);
    std::int64_t cost = 0;
    for (auto id : mst.edge_indices) {
        const auto& edge = edges[id];
        tree[edge.first].push_back(edge.second);
        tree[edge.second].push_back(edge.first);
        cost += edge.weight;
    }
    const HeavyPathLayout paths(tree, 0);
    const auto missing = std::numeric_limits<std::int64_t>::lowest();
    std::vector<std::int64_t> values(n, missing);
    for (auto id : mst.edge_indices) {
        const auto& edge = edges[id];
        const auto vertex = paths.parent(edge.first) == edge.second ? edge.first : edge.second;
        values[paths.position(vertex)] = edge.weight;
    }
    const SparseTable table(values, [](auto a, auto b) { return std::max(a, b); });
    std::vector<std::int64_t> answer;
    answer.reserve(edges.size());
    for (const auto& [u, v, weight] : edges) {
        assert(u != v);
        auto max_weight = missing;
        paths.for_each_range(u, v, true, [&](auto begin, auto end) {
            max_weight = std::max(max_weight, table.fold(begin, end));
        });
        answer.push_back(cost - max_weight + weight);
    }
    return answer;
}

}  // namespace cp
#endif
