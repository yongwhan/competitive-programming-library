// SPDX-License-Identifier: MIT
#ifndef CP_VERTEX_BICONNECTED_BLOCKS_HPP
#define CP_VERTEX_BICONNECTED_BLOCKS_HPP
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
// Undirected adjacency stores (neighbor, edge ID) pairs. The two
// directions of the same edge share an ID.
template<class Graph>
std::vector<std::vector<std::size_t>> vertex_biconnected_blocks(
    const Graph& graph, std::vector<bool>* bridge = nullptr) {
    using Id = std::size_t;
    auto n = graph.size();
    std::vector<std::vector<Id>> blocks;
    std::vector<Id> time(n), low(n), via(n,Id(-1)), next(n), parent(n,n), pending;
    Id clock = 0;
    for (Id root = 0; root < n; ++root) if (!time[root]) {
        time[root] = low[root] = ++clock;
        for (auto u = root; u < n;) {
            if (next[u] < graph[u].size()) {
                auto [vertex,edge] = graph[u][next[u]++];
                Id v = vertex, id = edge;
                if (id == via[u]) continue;
                if (time[v]) low[u] = std::min(low[u],time[v]);
                else {
                    via[v] = id;
                    time[v] = low[v] = ++clock;
                    parent[v] = u;
                    pending.push_back(v);
                    u = v;
                }
                continue;
            }
            auto p = parent[u];
            if (p == n) break;
            low[p] = std::min(low[p],low[u]);
            if (bridge) (*bridge)[via[u]] = low[u] > time[p];
            if (low[u] >= time[p]) {
                auto& block = blocks.emplace_back(1,p);
                Id v;
                do {
                    v = pending.back();
                    pending.pop_back();
                    block.push_back(v);
                } while (v != u);
            }
            u = p;
        }
        if (time[root] == clock) blocks.push_back({root});
    }
    return blocks;
}
} // namespace cp
#endif
