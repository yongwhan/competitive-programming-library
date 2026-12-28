// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_EULERIAN_TRAIL_HPP
#define CP_PRINT_EULERIAN_TRAIL_HPP
#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using std::optional;
using std::pair;
using std::size_t;
using std::vector;

enum class EulerianKind { directed, undirected };
struct EulerianTrail { vector<size_t> vertices, edges; };

inline optional<EulerianTrail> eulerian_trail(
    size_t n, const vector<pair<size_t,size_t>>& edges,
    EulerianKind kind) {
    using Id = size_t;
    using Step = pair<Id,Id>;
    if (!n) return {};
    if (edges.empty()) return EulerianTrail{{0},{}};
    const bool directed = kind == EulerianKind::directed;
    vector<vector<Step>> adj(n);
    vector<int> degree(n);
    for (Id i = edges.size(); i-- > 0;) {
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
    vector<Step> stack{{first == n ? start : first, edges.size()}};
    vector<bool> used(edges.size());
    EulerianTrail out;
    while (!stack.empty()) {
        auto [u,in] = stack.back();
        auto& row = adj[u];
        while (!row.empty() && used[row.back().second]) row.pop_back();
        if (row.empty()) {
            out.vertices.push_back(u);
            out.edges.push_back(in);
            stack.pop_back();
        } else {
            used[row.back().second] = true;
            stack.push_back(row.back());
            row.pop_back();
        }
    }
    out.edges.pop_back(); // The start vertex has no incoming edge.
    if (out.edges.size() != edges.size()) return {};
    std::reverse(out.vertices.begin(),out.vertices.end());
    std::reverse(out.edges.begin(),out.edges.end());
    return out;
}
} // namespace cp
#endif
