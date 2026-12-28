// SPDX-License-Identifier: MIT
#ifndef CP_VERTEX_BLOCKS_HPP
#define CP_VERTEX_BLOCKS_HPP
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
    vector<Indices> blocks;
    Indices tin(n), low(n), via(n,size_t(-1)), next(n), parent(n,n), pending;
    size_t timer = 0;
    for (size_t s = 0; s < n; ++s) if (!tin[s]) {
        tin[s] = low[s] = ++timer;
        for (auto u = s; u < n;) {
            if (next[u] < g[u].size()) {
                auto [v,e] = g[u][next[u]++];
                if (size_t(e) == via[u]) continue;
                if (tin[v]) low[u] = min(low[u],tin[v]);
                else {
                    tin[v] = low[v] = ++timer;
                    parent[v] = u;
                    via[v] = e;
                    pending.push_back(v);
                    u = v;
                }
                continue;
            }
            auto p = parent[u];
            if (p != n) {
                low[p] = min(low[p],low[u]);
                if (low[u] >= tin[p]) {
                    auto& block = blocks.emplace_back(1,p);
                    while (block.back() != u) {
                        block.push_back(pending.back());
                        pending.pop_back();
                    }
                }
            }
            u = p;
        }
        if (tin[s] == timer) blocks.push_back({s});
    }
    return blocks;
}
} // namespace cp
#endif
