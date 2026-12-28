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
    Indices next(n), id(n,n), low(n), parent(n,n), active;
    size_t count = 0;
    CP_FOR(s,n) for (auto u = id[s] == n ? s : n; u < n;) {
        if (id[u] == n) {
            id[u] = low[u] = active.size();
            active.push_back(u);
        }
        if (next[u] < graph[u].size()) {
            auto v = graph[u][next[u]++];
            if (id[v] == n) {
                parent[v] = u;
                u = v;
            } else if (id[v] < n) low[u] = min(low[u],id[v]);
            continue;
        }
        if (low[u] == id[u]) {
            ++count;
            size_t v;
            do {
                v = active.back();
                active.pop_back();
                id[v] = n+count;
            } while (v != u);
        }
        auto p = parent[u];
        if (p < n) low[p] = min(low[p],low[u]);
        u = p;
    }
    for (auto& i : id) i = n+count-i;
    return {count,std::move(id)};
}
}  // namespace cp
#endif
