// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BICONNECTIVITY_HPP
#define CP_PRINT_BICONNECTIVITY_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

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
    vector<vector<pair<int, int>>> g(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [u, v] = edges[id];
        if (u != v) { g[u].emplace_back(v,id); g[v].emplace_back(u,id); }
    }
    vector<int> time(n), low(n), via(n,-1), next(n), path, pending;
    int clock = 0;
    for (int root = 0; root < n; ++root) if (!time[root]) {
        int children = 0;
        path.push_back(root);
        time[root] = low[root] = ++clock;
        while (!path.empty()) {
            int u = path.back();
            if (next[u] < static_cast<int>(g[u].size())) {
                auto [v, id] = g[u][next[u]++];
                if (id == via[u]) continue;
                if (!time[v]) {
                    children += u == root;
                    via[v] = id;
                    pending.push_back(v);
                    time[v] = low[v] = ++clock;
                    path.push_back(v);
                } else low[u] = std::min(low[u],time[v]);
                continue;
            }
            path.pop_back();
            if (path.empty()) break;
            int p = path.back();
            low[p] = std::min(low[p],low[u]);
            out.bridge[via[u]] = low[u] > time[p];
            if (low[u] < time[p]) continue;
            if (p != root) out.articulation[p] = true;
            // Vertices below u have already finished their separate blocks.
            auto& block = out.vertex_blocks.emplace_back(1,p);
            int v;
            do {
                v = pending.back();
                pending.pop_back();
                block.push_back(v);
            } while (v != u);
        }
        out.articulation[root] = children > 1;
        if (!children) out.vertex_blocks.push_back({root});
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
