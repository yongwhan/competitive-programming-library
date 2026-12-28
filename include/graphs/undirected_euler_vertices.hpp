// SPDX-License-Identifier: MIT
#ifndef CP_UNDIRECTED_EULER_VERTICES_HPP
#define CP_UNDIRECTED_EULER_VERTICES_HPP
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::exchange;
using std::pair;
using std::size_t;
using std::vector;
using EulerAdjacency = vector<vector<pair<size_t,size_t>>>;

// Both directions of an undirected edge use the same edge ID.
inline Indices undirected_euler_vertices(const EulerAdjacency& g, size_t m, size_t s) {
    if (s >= g.size()) return {};
    size_t odd = 0;
    for (auto& row : g) odd += row.size()%2;
    if (odd != 2*(g[s].size()%2)) return {};
    Indices next(g.size()), stack{s}, path(m+1);
    auto end = path.size();
    vector<char> used(m);
    while (!stack.empty()) {
        auto u = stack.back();
        auto& i = next[u];
        if (i < g[u].size()) {
            auto [v,e] = g[u][i++];
            if (!exchange(used[e],1)) stack.push_back(v);
        } else {
            path[--end] = u;
            stack.pop_back();
        }
    }
    if (end) return {};
    return path;
}
} // namespace cp
#endif
