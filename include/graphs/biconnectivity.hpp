// SPDX-License-Identifier: MIT
#ifndef CP_BICONNECTIVITY_HPP
#define CP_BICONNECTIVITY_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "graphs/vertex_biconnected_blocks.hpp"

namespace cp {

struct Biconnectivity {
    std::vector<std::vector<std::size_t>> vertex_blocks;
    std::vector<bool> articulation;
    std::vector<bool> bridge;
    std::vector<std::vector<std::size_t>> edge_components;
};

// Undirected edges are keyed by their input index, so parallel edges are distinct.
// Self-loops have no effect on the decomposition and are never bridges.
inline Biconnectivity biconnectivity(
    std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
    Biconnectivity result{{}, std::vector<bool>(vertices), std::vector<bool>(edges.size()), {}};
    std::vector<std::vector<std::pair<std::size_t,std::size_t>>> graph(vertices);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        auto [u,v] = edges[id];
        assert(u < vertices && v < vertices);
        if (u != v) {
            graph[u].emplace_back(v,id);
            graph[v].emplace_back(u,id);
        }
    }
    result.vertex_blocks = vertex_biconnected_blocks(graph,&result.bridge);
    std::vector<std::size_t> memberships(vertices);
    for (const auto& block : result.vertex_blocks)
        for (auto v : block) result.articulation[v] = ++memberships[v] > 1;

    std::vector<bool> seen(vertices);
    for (std::size_t start = 0; start < vertices; ++start) {
        if (seen[start]) {
            continue;
        }
        auto& component = result.edge_components.emplace_back(1, start);
        seen[start] = true;
        for (std::size_t i = 0; i < component.size(); ++i) {
            for (auto [v,e] : graph[component[i]]) {
                if (!result.bridge[e] && !seen[v]) {
                    seen[v] = true;
                    component.push_back(v);
                }
            }
        }
    }
    return result;
}

}  // namespace cp
#endif
