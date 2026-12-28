// SPDX-License-Identifier: MIT
#ifndef CP_ROUTE_CONNECTIVITY_HPP
#define CP_ROUTE_CONNECTIVITY_HPP

#include <algorithm>
#include <cstddef>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "graphs/biconnectivity.hpp"
#include "graphs/dominator_tree.hpp"
#include "graphs/shortest_paths.hpp"
#include "trees/lowest_common_ancestor.hpp"

namespace cp {

// The input undirected graph must be connected.
class VertexAvoidance {
public:
    VertexAvoidance(std::size_t n, const std::vector<std::pair<std::size_t, std::size_t>>& edges)
        : articulation_(n), paths_(block_tree(n, edges), 0) {}

    bool reachable(std::size_t start, std::size_t finish, std::size_t forbidden) const {
        if (start == forbidden || finish == forbidden) return false;
        if (!articulation_[forbidden]) return true;
        return paths_.distance(start, forbidden) + paths_.distance(forbidden, finish)
            != paths_.distance(start, finish);
    }

private:
    AdjacencyList block_tree(
            std::size_t n, const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
        const auto blocks = biconnectivity(n, edges);
        articulation_ = blocks.articulation;
        AdjacencyList result(n + blocks.vertex_blocks.size());
        for (std::size_t i = 0; i < blocks.vertex_blocks.size(); ++i) {
            for (auto vertex : blocks.vertex_blocks[i]) {
                result[vertex].push_back(n + i);
                result[n + i].push_back(vertex);
            }
        }
        return result;
    }

    std::vector<bool> articulation_;
    LowestCommonAncestor paths_;
};

// All vertices on every directed route from start to finish, sorted by vertex.
inline std::vector<std::size_t> unavoidable_route_vertices(
        const AdjacencyList& graph, std::size_t start, std::size_t finish) {
    const auto parent = dominator_tree(graph, start);
    if (!parent[finish]) return {};
    std::vector<std::size_t> result{finish};
    while (finish != start) {
        finish = *parent[finish];
        result.push_back(finish);
    }
    std::sort(result.begin(), result.end());
    return result;
}

// All vertices on every shortest route (nonnegative weights with bounded sums).
inline std::vector<std::size_t> unavoidable_shortest_route_vertices(
        const std::vector<std::vector<WeightedEdge>>& graph, std::size_t start, std::size_t finish) {
    const auto distance = shortest_paths(graph, start);
    AdjacencyList tight(graph.size());
    for (std::size_t v = 0; v < graph.size(); ++v) {
        if (!distance[v]) continue;
        for (const auto& [to, weight] : graph[v]) {
            if (distance[to] && *distance[to] >= *distance[v] && *distance[to] - *distance[v] == weight) {
                tight[v].push_back(to);
            }
        }
    }
    return unavoidable_route_vertices(tight, start, finish);
}

// Minimum number of arcs realizing all given reachability requests.
inline std::size_t minimum_reachability_connection_count(const AdjacencyList& requests) {
    const auto n = requests.size();
    DisjointSet weak(n);
    std::size_t arcs = 0;
    for (std::size_t v = 0; v < n; ++v) {
        for (auto to : requests[v]) if (weak.unite(v, to)) ++arcs;
    }
    const auto components = strongly_connected_components(requests);
    std::vector<std::size_t> size(components.count);
    for (auto id : components.component) ++size[id];
    std::vector<bool> cyclic(n);
    for (std::size_t v = 0; v < n; ++v) {
        if (size[components.component[v]] <= 1) continue;
        const auto root = weak.find(v);
        if (!cyclic[root]) {
            cyclic[root] = true;
            ++arcs;
        }
    }
    return arcs;
}

}  // namespace cp
#endif
