// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CP_PRINT_STRONGLY_CONNECTED_COMPONENTS_HPP
#include "../notation.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using std::min;
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::vector;
using AdjacencyList = std::vector<std::vector<std::size_t>>;

struct StrongComponents {
    size_t count;
    Indices component;
};

// Iterative Tarjan. Component IDs are in topological order.
inline StrongComponents strongly_connected_components(const AdjacencyList& graph) {
    auto n = graph.size();
    // A nonactive ID is at least n. Slot n is the DFS parent of each root.
    Indices next(n), id(n,n), low(n+1), parent(n,n), active;
    size_t count = 0;
    CP_FOR(s,n) for (auto u = id[s] == n ? s : n; u < n;) {
        if (id[u] == n) {
            id[u] = low[u] = active.size();
            active.push_back(u);
        }
        if (next[u] < graph[u].size()) {
            auto v = graph[u][next[u]++];
            if (id[v] != n) low[u] = min(low[u],id[v]);
            else {
                parent[v] = u;
                u = v;
            }
        } else {
            if (low[u] == id[u]) {
                ++count;
                while (id[u] < n) {
                    id[active.back()] = n+count;
                    active.pop_back();
                }
            }
            auto p = parent[u];
            low[p] = min(low[p],low[u]);
            u = p;
        }
    }
    for (auto& i : id) i = n+count-i;
    return {count,std::move(id)};
}
}  // namespace cp
#endif
