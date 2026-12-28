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
    std::vector<Id> time(n), low(n), via(n,Id(-1)), next(n), path, pending;
    Id clock = 0;
    for (Id root = 0; root < n; ++root) if (!time[root]) {
        path.push_back(root);
        time[root] = low[root] = ++clock;
        while (!path.empty()) {
            auto u = path.back();
            if (next[u] < graph[u].size()) {
                auto [vertex,edge] = graph[u][next[u]++];
                Id v = vertex, id = edge;
                if (id == via[u]) continue;
                if (time[v]) low[u] = std::min(low[u],time[v]);
                else {
                    via[v] = id;
                    time[v] = low[v] = ++clock;
                    path.push_back(v);
                    pending.push_back(v);
                }
            } else {
                path.pop_back();
                if (path.empty()) break;
                auto p = path.back();
                low[p] = std::min(low[p],low[u]);
                if (bridge) (*bridge)[via[u]] = low[u] > time[p];
                if (low[u] < time[p]) continue;
                auto& block = blocks.emplace_back(1,p);
                Id v;
                do {
                    v = pending.back();
                    pending.pop_back();
                    block.push_back(v);
                } while (v != u);
            }
        }
        if (time[root] == clock) blocks.push_back({root});
    }
    return blocks;
}
} // namespace cp
#endif
