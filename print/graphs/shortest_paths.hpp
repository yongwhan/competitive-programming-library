// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SHORTEST_PATHS_HPP
#define CP_PRINT_SHORTEST_PATHS_HPP
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {
struct WeightedEdge { std::size_t to; std::uint64_t weight; };

inline std::vector<std::optional<std::uint64_t>> shortest_paths(
    const std::vector<std::vector<WeightedEdge>>& graph, std::size_t source) {
    using Item = std::pair<std::uint64_t, std::size_t>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> queue;
    std::vector<std::optional<std::uint64_t>> dist(graph.size());
    dist[source] = 0;
    queue.emplace(0, source);
    while (!queue.empty()) {
        auto [cost, u] = queue.top();
        queue.pop();
        if (dist[u] != cost) continue;
        for (auto [v, w] : graph[u]) {
            if (w > std::numeric_limits<std::uint64_t>::max() - cost) continue;
            if (!dist[v] || cost + w < *dist[v]) {
                dist[v] = cost + w;
                queue.emplace(*dist[v], v);
            }
        }
    }
    return dist;
}
} // namespace cp
#endif
