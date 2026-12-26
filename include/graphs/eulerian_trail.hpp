// SPDX-License-Identifier: MIT
#ifndef CP_EULERIAN_TRAIL_HPP
#define CP_EULERIAN_TRAIL_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

enum class EulerianKind { directed, undirected };

struct EulerianTrail {
    std::vector<std::size_t> vertices;
    std::vector<std::size_t> edges;  // Input edge indices, in traversal order.
};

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
    using Step = std::pair<std::size_t, std::size_t>;  // Destination and edge index.
    std::vector<std::vector<Step>> adjacency(vertices);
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
    std::vector<std::size_t> cursor(vertices);
    std::vector<bool> used(edges.size());
    std::vector<Step> stack;
    stack.reserve(edges.size() + 1);
    stack.emplace_back(origin, edges.size());
    EulerianTrail trail;
    trail.vertices.reserve(edges.size() + 1);
    trail.edges.reserve(edges.size());
    while (!stack.empty()) {
        const auto [from, incoming_edge] = stack.back();
        auto& next = cursor[from];
        const auto& outgoing = adjacency[from];
        while (next < outgoing.size() && used[outgoing[next].second]) {
            ++next;
        }
        if (next < outgoing.size()) {
            const auto step = outgoing[next++];
            used[step.second] = true;
            stack.push_back(step);
        } else {
            trail.vertices.push_back(from);
            if (incoming_edge != edges.size()) {
                trail.edges.push_back(incoming_edge);
            }
            stack.pop_back();
        }
    }
    if (trail.edges.size() != edges.size()) {
        return std::nullopt;
    }
    std::reverse(trail.vertices.begin(), trail.vertices.end());
    std::reverse(trail.edges.begin(), trail.edges.end());
    return trail;
}

}  // namespace cp
#endif
