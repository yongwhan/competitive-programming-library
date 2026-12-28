// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BICONNECTIVITY_HPP
#define CP_PRINT_BICONNECTIVITY_HPP
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <utility>
#include <vector>

namespace cp {
using std::vector;

struct Biconnectivity {
    vector<vector<int>> vertex_blocks, edge_components;
    vector<bool> articulation, bridge;
};

inline Biconnectivity biconnectivity(
    int n, const vector<std::pair<std::size_t, std::size_t>>& edges) {
    Biconnectivity out{{}, {}, vector<bool>(n), vector<bool>(edges.size())};
    vector<vector<std::pair<int, int>>> g(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [u, v] = edges[id];
        if (u != v) { g[u].emplace_back(v,id); g[v].emplace_back(u,id); }
    }
    vector<int> time(n), low(n), via(n,-1), next(n), stamp(n), path, pending;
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
                if (!time[v] || time[v] < time[u]) pending.push_back(id);
                if (!time[v]) {
                    children += u == root;
                    via[v] = id;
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
            auto& block = out.vertex_blocks.emplace_back();
            int token = static_cast<int>(out.vertex_blocks.size()), id;
            do {
                id = pending.back();
                pending.pop_back();
                auto [a, b] = edges[id];
                for (auto v : {a,b}) if (stamp[v] != token) {
                    stamp[v] = token;
                    block.push_back(static_cast<int>(v));
                }
            } while (id != via[u]);
        }
        out.articulation[root] = children > 1;
        if (!children) out.vertex_blocks.push_back({root});
    }
    std::fill(stamp.begin(),stamp.end(),0);
    for (int u = 0; u < n; ++u) if (!stamp[u]) {
        auto& group = out.edge_components.emplace_back(1,u);
        stamp[u] = 1;
        for (std::size_t i = 0; i < group.size(); ++i) {
            for (auto [v,id] : g[group[i]]) if (!out.bridge[id] && !stamp[v]) {
                stamp[v] = 1;
                group.push_back(v);
            }
        }
    }
    return out;
}
} // namespace cp
#endif
