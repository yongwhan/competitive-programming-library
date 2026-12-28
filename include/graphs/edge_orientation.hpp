// SPDX-License-Identifier: MIT
#ifndef CP_EDGE_ORIENTATION_HPP
#define CP_EDGE_ORIENTATION_HPP

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "graphs/biconnectivity.hpp"

namespace cp {
namespace orientation_detail {

using Edges = std::vector<std::pair<std::size_t, std::size_t>>;

struct DfsForest {
    std::vector<std::size_t> order, entered, parent_edge;
};

inline DfsForest edge_forest(std::size_t n, const Edges& edges) {
    std::vector<Edges> adjacency(n);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto [u, v] = edges[i];
        adjacency[u].emplace_back(v, i);
        adjacency[v].emplace_back(u, i);
    }
    DfsForest result{{}, std::vector<std::size_t>(n, n), std::vector<std::size_t>(n, edges.size())};
    Edges stack;
    const auto enter = [&](std::size_t vertex) {
        result.entered[vertex] = result.order.size();
        result.order.push_back(vertex);
        stack.emplace_back(vertex, 0);
    };
    for (std::size_t root = 0; root < n; ++root) {
        if (result.entered[root] != n) continue;
        enter(root);
        while (!stack.empty()) {
            auto& [v, next] = stack.back();
            if (next == adjacency[v].size()) {
                stack.pop_back();
                continue;
            }
            const auto [to, edge] = adjacency[v][next++];
            if (result.entered[to] != n) continue;
            result.parent_edge[to] = edge;
            enter(to);
        }
    }
    return result;
}

}  // namespace orientation_detail

// Orient each edge however needed to make the graph strongly connected.
inline std::optional<orientation_detail::Edges> strong_orientation(
        std::size_t n, orientation_detail::Edges edges) {
    const auto blocks = biconnectivity(n, edges);
    if (blocks.edge_components.size() > 1) return std::nullopt;
    const auto forest = orientation_detail::edge_forest(n, edges);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        auto& [u, v] = edges[id];
        if (forest.entered[u] > forest.entered[v]) std::swap(u, v);
        if (forest.parent_edge[v] != id) std::swap(u, v);
    }
    return edges;
}

inline std::optional<orientation_detail::Edges> even_outdegree_orientation(
        std::size_t n, orientation_detail::Edges edges) {
    const auto forest = orientation_detail::edge_forest(n, edges);
    std::vector<bool> odd(n);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        const auto [u, v] = edges[id];
        if (forest.parent_edge[u] != id && forest.parent_edge[v] != id) odd[u] = !odd[u];
    }
    for (auto it = forest.order.rbegin(); it != forest.order.rend(); ++it) {
        const auto v = *it;
        const auto id = forest.parent_edge[v];
        if (id == edges.size()) {
            if (odd[v]) return std::nullopt;
            continue;
        }
        auto& [first, second] = edges[id];
        const auto parent = first == v ? second : first;
        if (odd[v]) {
            first = v;
            second = parent;
        } else {
            first = parent;
            second = v;
            odd[parent] = !odd[parent];
        }
    }
    return edges;
}

}  // namespace cp
#endif
