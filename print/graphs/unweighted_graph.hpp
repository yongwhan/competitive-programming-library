// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_UNWEIGHTED_GRAPH_HPP
#define CP_PRINT_UNWEIGHTED_GRAPH_HPP
#include <cstddef>
#include <optional>
#include <vector>

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;

inline std::vector<std::optional<std::size_t>> breadth_first_distances(
    const AdjacencyList& graph, std::size_t source) {
    std::vector<std::optional<std::size_t>> distance(graph.size());
    std::vector<std::size_t> queue{source};
    distance[source] = 0;
    for (std::size_t i = 0; i < queue.size(); ++i) {
        for (auto v : graph[queue[i]]) if (!distance[v]) {
            distance[v] = *distance[queue[i]] + 1;
            queue.push_back(v);
        }
    }
    return distance;
}

inline std::optional<std::vector<std::size_t>> topological_order(const AdjacencyList& graph) {
    std::vector<std::size_t> incoming(graph.size()), order;
    for (const auto& edges : graph) for (auto v : edges) ++incoming[v];
    for (std::size_t v = 0; v < graph.size(); ++v) if (!incoming[v]) order.push_back(v);
    for (std::size_t i = 0; i < order.size(); ++i) {
        for (auto v : graph[order[i]]) if (!--incoming[v]) order.push_back(v);
    }
    if (order.size() != graph.size()) return std::nullopt;
    return order;
}

} // namespace cp
#endif
