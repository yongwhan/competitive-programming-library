// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CP_PRINT_STRONGLY_CONNECTED_COMPONENTS_HPP

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::vector;

using AdjacencyList = vector<Indices>;

struct StrongComponents {
    size_t count;
    Indices component;
};

// Iterative Tarjan. Component IDs are in topological order.
inline StrongComponents strongly_connected_components(const AdjacencyList& graph) {
    auto n = graph.size();
    Indices next(n), id(n,n), low(n), path, active;
    auto enter = [&](size_t v) {
        id[v] = low[v] = active.size();
        active.push_back(v);
        path.push_back(v);
    };
    size_t count = 0;
    for (size_t s = 0; s < n; ++s) if (id[s] == n) {
        enter(s);
        while (!path.empty()) {
            auto u = path.back();
            if (next[u] < graph[u].size()) {
                auto v = graph[u][next[u]++];
                if (id[v] == n) enter(v);
                else if (id[v] < n) low[u] = std::min(low[u],id[v]);
                continue;
            }
            path.pop_back();
            if (!path.empty()) {
                auto p = path.back();
                low[p] = std::min(low[p],low[u]);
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
        }
    }
    for (auto& i : id) i = n+count-i;
    return {count,std::move(id)};
}
}  // namespace cp
#endif
