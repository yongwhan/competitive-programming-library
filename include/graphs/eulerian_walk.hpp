// SPDX-License-Identifier: MIT
#ifndef CP_EULERIAN_WALK_HPP
#define CP_EULERIAN_WALK_HPP
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using EulerAdjacency = std::vector<std::vector<std::pair<std::size_t,std::size_t>>>;
struct EulerianTrail { Indices vertices, edges; };

// Adjacency entries are (destination, edge ID); the two directions of
// an undirected edge share an ID. Start and adjacency encode the graph.
inline std::optional<EulerianTrail> eulerian_walk(
    const EulerAdjacency& adj, std::size_t edges, std::size_t start) {
    auto n = adj.size(), required = n;
    if (start >= n) return {};
    EulerAdjacency::value_type path{{start,edges}};
    Indices next(n);
    std::vector<bool> used(edges);
    EulerianTrail out{Indices(edges+1),Indices(edges)};
    auto left = edges;
    while (!path.empty()) {
        auto [u,in] = path.back();
        auto& i = next[u];
        auto& row = adj[u];
        if (i < row.size()) {
            auto step = row[i++];
            if (!used[step.second]) {
                used[step.second] = true;
                path.push_back(step);
            }
        } else {
            if (required != n && required != u) return {};
            out.vertices[left] = u;
            path.pop_back();
            if (!path.empty()) {
                out.edges[--left] = in;
                required = path.back().first;
            }
        }
    }
    if (left) return {};
    return out;
}
} // namespace cp
#endif
