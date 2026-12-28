// SPDX-License-Identifier: MIT

#ifndef CP_SHORTEST_PATHS_HPP
#define CP_SHORTEST_PATHS_HPP

#include <algorithm>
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

struct ShortestPathsResult {
    std::vector<std::optional<std::uint64_t>> distance;
    // A predecessor vertex for each reachable vertex. The source is its own
    // predecessor; unreachable vertices have predecessor distance.size().
    std::vector<std::size_t> predecessor;

    std::vector<std::size_t> path_to(std::size_t target) const {
        assert(target < distance.size());
        if (!distance[target]) {
            return {};
        }
        std::vector<std::size_t> path{target};
        while (predecessor[path.back()] != path.back()) {
            path.push_back(predecessor[path.back()]);
        }
        std::reverse(path.begin(), path.end());
        return path;
    }
};

namespace detail {

inline std::vector<std::optional<std::uint64_t>> dijkstra_distances(
    const std::vector<std::vector<WeightedEdge>>& graph, std::size_t source,
    std::vector<std::size_t>* predecessor) {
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
                if (predecessor != nullptr) {
                    (*predecessor)[edge.to] = vertex;
                }
                ready.emplace(next, edge.to);
            }
        }
    }
    return distance;
}

}  // namespace detail

// Requires valid vertex indices. Distances larger than UINT64_MAX are absent.
inline std::vector<std::optional<std::uint64_t>> shortest_paths(
    const std::vector<std::vector<WeightedEdge>>& graph, std::size_t source) {
    return detail::dijkstra_distances(graph, source, nullptr);
}

inline ShortestPathsResult shortest_paths_with_predecessors(
    const std::vector<std::vector<WeightedEdge>>& graph, std::size_t source) {
    assert(source < graph.size());
    ShortestPathsResult result;
    result.predecessor.assign(graph.size(), graph.size());
    result.predecessor[source] = source;
    result.distance = detail::dijkstra_distances(graph, source, &result.predecessor);
    return result;
}

}  // namespace cp

#endif
