// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_VERTEX_BLOCKS_HPP
#define CP_PRINT_VERTEX_BLOCKS_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::min;
using std::size_t;
using std::vector;

template<class Graph>
vector<Indices> vertex_blocks(const Graph& g) {
    auto n = g.size();
    Indices tin(n), low(n+1), next(n), parent(n,n), pending;
    vector<Indices> blocks;
    size_t time = 0;
    REP(s,n) if (!tin[s]) {
        for (auto u = s; u < n;) {
            if (!tin[u]) tin[u] = low[u] = ++time;
            if (next[u] < g[u].size()) {
                auto [v,edge] = g[u][next[u]++];
                // Including the parent edge can lower low[u] only to tin[parent[u]].
                // Equality still closes a vertex block.
                if (tin[v]) low[u] = min(low[u],tin[v]);
                else {
                    parent[v] = u;
                    pending.push_back(v);
                    u = v;
                }
            } else {
                auto p = parent[u];
                if (p != n && low[u] >= tin[p]) {
                    auto& block = blocks.emplace_back(1,p);
                    do {
                        block.push_back(pending.back());
                        pending.pop_back();
                    } while (block.back() != u);
                }
                low[p] = min(low[p],low[u]);
                u = p;
            }
        }
        if (tin[s] == time) blocks.push_back({s});
    }
    return blocks;
}
} // namespace cp
#endif
