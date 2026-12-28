// SPDX-License-Identifier: MIT
#ifndef CP_BELLMAN_FORD_HPP
#define CP_BELLMAN_FORD_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct BellmanFordEdge {
    std::size_t from;
    std::size_t to;
    std::int64_t weight;
};

struct BellmanFordResult {
    // Empty for unreachable vertices and for vertices with no lower bound.
    std::vector<std::optional<std::int64_t>> distance;
    std::vector<bool> negative_infinite;
};

namespace detail {

inline std::int64_t checked_path_sum(std::int64_t base, std::int64_t weight) {
    if ((weight > 0 && base > std::numeric_limits<std::int64_t>::max() - weight) ||
        (weight < 0 && base < std::numeric_limits<std::int64_t>::min() - weight)) {
        throw std::overflow_error("signed path distance overflow");
    }
    return base + weight;
}

inline BellmanFordResult bellman_ford_relax(
    std::vector<std::optional<std::int64_t>> initial, const std::vector<BellmanFordEdge>& edges) {
    const auto vertices = initial.size();
    BellmanFordResult result{std::move(initial), std::vector<bool>(vertices)};
    auto& distance = result.distance;
    const auto candidate = [&](const BellmanFordEdge& edge) -> std::optional<std::int64_t> {
        assert(edge.from < vertices && edge.to < vertices);
        if (!distance[edge.from]) {
            return std::nullopt;
        }
        return checked_path_sum(*distance[edge.from], edge.weight);
    };

    for (std::size_t pass = 1; pass < vertices; ++pass) {
        bool changed = false;
        for (const auto& edge : edges) {
            const auto next = candidate(edge);
            if (next && (!distance[edge.to] || *next < *distance[edge.to])) {
                distance[edge.to] = next;
                changed = true;
            }
        }
        if (!changed) {
            return result;
        }
    }

    // Improvements after V-1 passes seed the vertices with no shortest distance.
    std::vector<std::size_t> affected;
    for (const auto& edge : edges) {
        const auto next = candidate(edge);
        if (next && (!distance[edge.to] || *next < *distance[edge.to]) &&
            !result.negative_infinite[edge.to]) {
            result.negative_infinite[edge.to] = true;
            affected.push_back(edge.to);
        }
    }
    if (affected.empty()) {
        return result;
    }
    std::vector<std::vector<std::size_t>> outgoing(vertices);
    for (const auto& edge : edges) {
        outgoing[edge.from].push_back(edge.to);
    }
    for (std::size_t i = 0; i < affected.size(); ++i) {
        const auto from = affected[i];
        distance[from].reset();
        for (const auto to : outgoing[from]) {
            if (!result.negative_infinite[to]) {
                result.negative_infinite[to] = true;
                affected.push_back(to);
            }
        }
    }
    return result;
}

}  // namespace detail

// Requires source and edge endpoints in [0, vertices). Throws if a relaxation
// would require a sum outside signed 64-bit range.
inline BellmanFordResult bellman_ford(
    std::size_t vertices, const std::vector<BellmanFordEdge>& edges, std::size_t source) {
    assert(source < vertices);
    std::vector<std::optional<std::int64_t>> initial(vertices);
    initial[source] = 0;
    return detail::bellman_ford_relax(std::move(initial), edges);
}

// Each edge encodes x[to] - x[from] <= weight. Returns nullopt on inconsistency.
inline std::optional<std::vector<std::int64_t>> difference_constraints(
    std::size_t vertices, const std::vector<BellmanFordEdge>& edges) {
    const auto result = detail::bellman_ford_relax(
        std::vector<std::optional<std::int64_t>>(vertices, 0), edges);
    std::vector<std::int64_t> solution;
    solution.reserve(vertices);
    for (const auto& distance : result.distance) {
        if (!distance) {
            return std::nullopt;
        }
        solution.push_back(*distance);
    }
    return solution;
}

}  // namespace cp

#endif
