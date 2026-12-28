// SPDX-License-Identifier: MIT
#ifndef CP_EULERIAN_TRAIL_HPP
#define CP_EULERIAN_TRAIL_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "graphs/eulerian_walk.hpp"

namespace cp {

enum class EulerianKind { directed, undirected };

// Uses every edge exactly once. An optional start constrains the first vertex.
inline std::optional<EulerianTrail> eulerian_trail(
    std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges,
    EulerianKind kind, std::optional<std::size_t> start = std::nullopt) {
    if (vertices == 0 || (start && *start >= vertices)) {
        return std::nullopt;
    }
    if (edges.empty()) {
        return EulerianTrail{{start.value_or(0)}, {}};
    }

    const bool directed = kind == EulerianKind::directed;
    EulerAdjacency adjacency(vertices);
    std::vector<std::size_t> incoming(vertices);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto [from, to] = edges[i];
        assert(from < vertices && to < vertices);
        adjacency[from].emplace_back(to, i);
        if (directed) {
            ++incoming[to];
        } else {
            adjacency[to].emplace_back(from, i);
        }
    }

    std::size_t first = vertices, end = vertices, active = vertices;
    for (std::size_t v = 0; v < vertices; ++v) {
        const auto degree = adjacency[v].size();
        if (active == vertices && degree != 0) {
            active = v;
        }
        if (directed) {
            if (degree > incoming[v]) {
                if (degree - incoming[v] != 1 || first != vertices) {
                    return std::nullopt;
                }
                first = v;
            } else if (incoming[v] > degree) {
                if (incoming[v] - degree != 1 || end != vertices) {
                    return std::nullopt;
                }
                end = v;
            }
        } else if (degree % 2 != 0) {
            if (first == vertices) {
                first = v;
            } else if (end == vertices) {
                end = v;
            } else {
                return std::nullopt;
            }
        }
    }
    if ((first == vertices) != (end == vertices)) {
        return std::nullopt;
    }
    if (start && (adjacency[*start].empty() ||
                  (first != vertices && *start != first && (directed || *start != end)))) {
        return std::nullopt;
    }

    const auto origin = start.value_or(first == vertices ? active : first);
    return eulerian_walk(adjacency, edges.size(), origin);
}

}  // namespace cp
#endif
