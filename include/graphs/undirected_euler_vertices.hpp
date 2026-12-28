// SPDX-License-Identifier: MIT
#ifndef CP_UNDIRECTED_EULER_VERTICES_HPP
#define CP_UNDIRECTED_EULER_VERTICES_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using Flags = std::vector<bool>;
using std::pair;
using std::reverse;
using std::size_t;
using std::vector;
using EulerAdjacency = vector<vector<pair<size_t,size_t>>>;

// Both directions of an undirected edge use the same edge ID.
inline Indices undirected_euler_vertices(const EulerAdjacency& g, size_t m, size_t s) {
    if (s >= g.size()) return {};
    size_t odd = 0;
    for (auto& row : g) odd += row.size()%2;
    if (odd && (odd != 2 || g[s].size()%2 == 0)) return {};
    Indices next(g.size()), stack{s}, path;
    Flags used(m);
    while (!stack.empty()) {
        auto u = stack.back();
        auto& i = next[u];
        if (i == g[u].size()) {
            path.push_back(u);
            stack.pop_back();
        } else {
            auto [v,e] = g[u][i++];
            if (!used[e]) {
                used[e] = true;
                stack.push_back(v);
            }
        }
    }
    if (path.size() != m+1) return {};
    reverse(path.begin(),path.end());
    return path;
}
} // namespace cp
#endif
