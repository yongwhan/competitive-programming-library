// SPDX-License-Identifier: MIT
#ifndef CP_DAG_SHORTEST_PATHS_HPP
#define CP_DAG_SHORTEST_PATHS_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "graphs/bellman_ford.hpp"
#include "graphs/unweighted_graph.hpp"

namespace cp {

struct DagEdge {
    std::size_t to;
    std::int64_t weight;
};

// A cycle anywhere returns nullopt. In a DAG, unreachable vertices have no distance.
inline std::optional<std::vector<std::optional<std::int64_t>>> dag_shortest_paths(
    const std::vector<std::vector<DagEdge>>& graph, std::size_t source) {
    assert(source < graph.size());
    AdjacencyList neighbors(graph.size());
    for (std::size_t from = 0; from < graph.size(); ++from) {
        neighbors[from].reserve(graph[from].size());
        for (const auto& edge : graph[from]) {
            neighbors[from].push_back(edge.to);
        }
    }
    const auto order = topological_order(neighbors);
    if (!order) {
        return std::nullopt;
    }

    std::vector<std::optional<std::int64_t>> distance(graph.size());
    distance[source] = 0;
    for (const auto from : *order) {
        if (!distance[from]) {
            continue;
        }
        for (const auto& edge : graph[from]) {
            const auto next = detail::checked_path_sum(*distance[from], edge.weight);
            if (!distance[edge.to] || next < *distance[edge.to]) {
                distance[edge.to] = next;
            }
        }
    }
    return distance;
}

}  // namespace cp
#endif
