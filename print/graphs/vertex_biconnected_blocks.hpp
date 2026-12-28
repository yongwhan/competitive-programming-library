// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_VERTEX_BICONNECTED_BLOCKS_HPP
#define CP_PRINT_VERTEX_BICONNECTED_BLOCKS_HPP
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
vector<Indices> vertex_biconnected_blocks(const Graph& g, vector<bool>* bridge = nullptr) {
    auto n = g.size();
    vector<Indices> blocks;
    Indices tin(n), low(n), via(n,size_t(-1)), next(n), parent(n,n), pending;
    size_t timer = 0;
    CP_FOR(s,n) if (!tin[s]) {
        tin[s] = low[s] = ++timer;
        for (auto u = s; u < n;) {
            if (next[u] < g[u].size()) {
                auto [v,e] = g[u][next[u]++];
                if (e == via[u]) continue;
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
                if (bridge) (*bridge)[via[u]] = low[u] > tin[p];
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
