// SPDX-License-Identifier: MIT
#ifndef CP_FLOYD_WARSHALL_HPP
#define CP_FLOYD_WARSHALL_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "graphs/bellman_ford.hpp"

namespace cp {

struct FloydWarshallResult {
    // distance[from][to] is empty if unreachable or unbounded below.
    std::vector<std::vector<std::optional<std::int64_t>>> distance;
    std::vector<std::vector<bool>> negative_infinite;
};

// Directed edges, with endpoints in [0, vertices). Throws on an out-of-range sum.
inline FloydWarshallResult floyd_warshall(
    std::size_t vertices, const std::vector<BellmanFordEdge>& edges) {
    using Distance = std::optional<std::int64_t>;
    FloydWarshallResult result{
        std::vector(vertices, std::vector<Distance>(vertices)),
        std::vector(vertices, std::vector<bool>(vertices))};
    auto& distance = result.distance;
    for (std::size_t v = 0; v < vertices; ++v) {
        distance[v][v] = 0;
    }
    for (const auto& edge : edges) {
        assert(edge.from < vertices && edge.to < vertices);
        auto& best = distance[edge.from][edge.to];
        if (!best || edge.weight < *best) {
            best = edge.weight;
        }
    }

    std::vector<std::size_t> negative_pivots;
    for (std::size_t pivot = 0; pivot < vertices; ++pivot) {
        const auto& suffixes = distance[pivot];
        if (*suffixes[pivot] < 0) {
            // Every route through this pivot is unbounded. Propagate reachability later.
            negative_pivots.push_back(pivot);
            continue;
        }
        for (auto& row : distance) {
            if (!row[pivot]) {
                continue;
            }
            const auto prefix = *row[pivot];
            for (std::size_t to = 0; to < vertices; ++to) {
                if (suffixes[to]) {
                    const auto candidate = detail::checked_path_sum(prefix, *suffixes[to]);
                    if (!row[to] || candidate < *row[to]) {
                        row[to] = candidate;
                    }
                }
            }
        }
    }

    auto& unbounded = result.negative_infinite;
    for (const auto pivot : negative_pivots) {
        for (std::size_t from = 0; from < vertices; ++from) {
            if (!distance[from][pivot] && !unbounded[from][pivot]) {
                continue;
            }
            for (std::size_t to = 0; to < vertices; ++to) {
                if (distance[pivot][to] || unbounded[pivot][to]) {
                    unbounded[from][to] = true;
                }
            }
        }
    }
    for (std::size_t from = 0; from < vertices; ++from) {
        for (std::size_t to = 0; to < vertices; ++to) {
            if (unbounded[from][to]) {
                distance[from][to].reset();
            }
        }
    }
    return result;
}

}  // namespace cp

#endif
