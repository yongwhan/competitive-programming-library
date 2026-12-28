// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_EULERIAN_TRAIL_HPP
#define CP_PRINT_EULERIAN_TRAIL_HPP
#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>
#include "graphs/eulerian_walk.hpp"

namespace cp {
using std::optional;
using std::pair;
using std::size_t;
using std::vector;

enum class EulerianKind { directed, undirected };

inline optional<EulerianTrail> eulerian_trail(
    size_t n, const vector<pair<size_t,size_t>>& edges,
    EulerianKind kind) {
    using Id = size_t;
    if (!n) return {};
    if (edges.empty()) return EulerianTrail{{0},{}};
    const bool directed = kind == EulerianKind::directed;
    EulerAdjacency adj(n);
    vector<int> degree(n);
    for (Id i = 0; i < edges.size(); ++i) {
        auto [u,v] = edges[i];
        adj[u].emplace_back(v,i);
        ++degree[u];
        degree[v] += directed ? -1 : 1;
        if (!directed) adj[v].emplace_back(u,i);
    }
    Id start = n, first = n, last = n;
    for (Id u = 0; u < n; ++u) {
        if (start == n && !adj[u].empty()) start = u;
        int diff = directed ? degree[u] : degree[u]%2 ? (first == n ? 1 : -1) : 0;
        if (diff == 1 && first == n) first = u;
        else if (diff == -1 && last == n) last = u;
        else if (diff) return {};
    }
    if ((first == n) != (last == n)) return {};
    return eulerian_walk(adj,edges.size(),first == n ? start : first);
}
} // namespace cp
#endif
