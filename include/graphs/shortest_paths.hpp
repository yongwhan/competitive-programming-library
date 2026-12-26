// SPDX-License-Identifier: MIT

#ifndef CP_SHORTEST_PATHS_HPP
#define CP_SHORTEST_PATHS_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

struct WeightedEdge {
    std::size_t to;
    std::uint64_t weight;
};

// Requires valid vertex indices and shortest distances that fit in uint64_t.
inline std::vector<std::optional<std::uint64_t>> shortest_paths(
    const std::vector<std::vector<WeightedEdge>>& graph, std::size_t source) {
    assert(source < graph.size());
    using Candidate = std::pair<std::uint64_t, std::size_t>;
    std::priority_queue<Candidate, std::vector<Candidate>, std::greater<Candidate>> ready;
    std::vector<std::optional<std::uint64_t>> distance(graph.size());
    distance[source] = 0;
    ready.emplace(0, source);

    while (!ready.empty()) {
        const auto [cost, vertex] = ready.top();
        ready.pop();
        if (cost != distance[vertex]) {
            continue;
        }
        for (const auto& edge : graph[vertex]) {
            assert(edge.to < graph.size());
            if (edge.weight > std::numeric_limits<std::uint64_t>::max() - cost) {
                continue;
            }
            const auto next = cost + edge.weight;
            if (!distance[edge.to] || next < *distance[edge.to]) {
                distance[edge.to] = next;
                ready.emplace(next, edge.to);
            }
        }
    }
    return distance;
}

}  // namespace cp

#endif
