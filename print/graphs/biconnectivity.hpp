// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BICONNECTIVITY_HPP
#define CP_PRINT_BICONNECTIVITY_HPP
#include <cstddef>
#include <utility>
#include <vector>
#include "graphs/vertex_biconnected_blocks.hpp"

namespace cp {
using std::pair;
using std::size_t;
using std::vector;

struct Biconnectivity {
    vector<vector<int>> vertex_blocks, edge_components;
    vector<bool> articulation, bridge;
};

inline Biconnectivity biconnectivity(
    int n, const vector<pair<size_t, size_t>>& edges) {
    Biconnectivity out{{}, {}, vector<bool>(n), vector<bool>(edges.size())};
    vector<vector<pair<size_t,size_t>>> g(n);
    for (size_t id = 0; id < edges.size(); ++id) {
        auto [u, v] = edges[id];
        if (u != v) { g[u].emplace_back(v,id); g[v].emplace_back(u,id); }
    }
    vector<size_t> memberships(n);
    for (auto& block : vertex_biconnected_blocks(g,&out.bridge)) {
        out.vertex_blocks.emplace_back(block.begin(),block.end());
        for (auto v : block) out.articulation[v] = ++memberships[v] > 1;
    }
    vector<bool> seen(n);
    for (int u = 0; u < n; ++u) if (!seen[u]) {
        auto& group = out.edge_components.emplace_back(1,u);
        seen[u] = true;
        for (size_t i = 0; i < group.size(); ++i) {
            for (auto [v,id] : g[group[i]]) if (!out.bridge[id] && !seen[v]) {
                seen[v] = true;
                group.push_back(v);
            }
        }
    }
    return out;
}
} // namespace cp
#endif
