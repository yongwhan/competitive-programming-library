// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BICONNECTIVITY_HPP
#define CP_PRINT_BICONNECTIVITY_HPP
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <utility>
#include <vector>

namespace cp {
struct Biconnectivity {
    std::vector<std::vector<std::size_t>> vertex_blocks, edge_components;
    std::vector<bool> articulation, bridge;
};

// Skip only the incoming edge ID, never every edge to the parent vertex.
inline Biconnectivity biconnectivity(
    int n, const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
    Biconnectivity out{{}, {}, std::vector<bool>(n), std::vector<bool>(edges.size())};
    std::vector<std::vector<int>> incident(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [u, v] = edges[id];
        if (u != v) { incident[u].push_back(id); incident[v].push_back(id); }
    }
    auto other = [&](int id, int u) {
        auto [a, b] = edges[id];
        return static_cast<int>(a) == u ? static_cast<int>(b) : static_cast<int>(a);
    };
    std::vector<int> entered(n, -1), low(n), via(n, -1), cursor(n), stack, pending;
    std::vector<int> in_block(n, -1);
    int clock = 0;
    for (int root = 0; root < n; ++root) if (entered[root] == -1) {
        int children = 0;
        stack.push_back(root);
        entered[root] = low[root] = clock++;
        while (!stack.empty()) {
            int u = stack.back();
            if (cursor[u] < static_cast<int>(incident[u].size())) {
                int id = incident[u][cursor[u]++], v = other(id, u);
                if (id == via[u]) continue;
                if (entered[v] == -1) {
                    if (u == root) ++children;
                    via[v] = id;
                    entered[v] = low[v] = clock++;
                    pending.push_back(id);
                    stack.push_back(v);
                } else if (entered[v] < entered[u]) {
                    low[u] = std::min(low[u], entered[v]);
                    pending.push_back(id);
                }
                continue;
            }
            stack.pop_back();
            if (u == root) {
                out.articulation[u] = children > 1;
                if (!children) out.vertex_blocks.push_back({static_cast<std::size_t>(u)});
                continue;
            }
            int p = stack.back();
            low[p] = std::min(low[p], low[u]);
            out.bridge[via[u]] = low[u] > entered[p];
            if (low[u] < entered[p]) continue;
            if (p != root) out.articulation[p] = true;
            int block = static_cast<int>(out.vertex_blocks.size()), id;
            auto& vertices = out.vertex_blocks.emplace_back();
            do {
                id = pending.back();
                pending.pop_back();
                auto [a, b] = edges[id];
                for (auto v : {a, b}) if (in_block[v] != block) {
                    in_block[v] = block;
                    vertices.push_back(v);
                }
            } while (id != via[u]);
        }
    }
    std::vector<bool> used(n);
    for (int root = 0; root < n; ++root) if (!used[root]) {
        auto& group = out.edge_components.emplace_back(1, root);
        used[root] = true;
        for (std::size_t i = 0; i < group.size(); ++i) {
            for (int id : incident[group[i]]) if (!out.bridge[id]) {
                int v = other(id, static_cast<int>(group[i]));
                if (!used[v]) { used[v] = true; group.push_back(v); }
            }
        }
    }
    return out;
}
} // namespace cp
#endif
