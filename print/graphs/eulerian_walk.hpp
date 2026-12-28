// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_EULERIAN_WALK_HPP
#define CP_PRINT_EULERIAN_WALK_HPP
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using Flags = std::vector<bool>;
using std::optional;
using std::pair;
using std::size_t;
using std::vector;
using Indices = std::vector<std::size_t>;
using EulerAdjacency = vector<vector<pair<size_t,size_t>>>;
struct EulerianTrail { Indices vertices, edges; };

// Adjacency entries are (destination, edge ID); the two directions of
// an undirected edge share an ID. Start and adjacency encode the graph.
inline optional<EulerianTrail> eulerian_walk(
    const EulerAdjacency& adj, size_t m, size_t start) {
    auto n = adj.size(), need = n, end = m+1;
    if (start >= n) return {};
    EulerianTrail out{Indices(m+1),Indices(m)};
    auto& v = out.vertices;
    auto& e = out.edges;
    Indices next(n);
    Flags used(m);
    // The live walk occupies the prefix. Each unwind fills the suffix.
    v[0] = start;
    for (size_t depth = 1; depth;) {
        auto u = v[depth-1];
        auto& i = next[u];
        if (i < adj[u].size()) {
            auto [to,id] = adj[u][i++];
            if (!used[id]) {
                used[id] = true;
                e[depth-1] = id;
                v[depth++] = to;
            }
        } else {
            if (need != n && need != u) return {};
            v[--end] = u;
            if (--depth) {
                e[end-1] = e[depth-1];
                need = v[depth-1];
            }
        }
    }
    if (end) return {};
    return out;
}
} // namespace cp
#endif
