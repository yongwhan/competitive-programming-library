// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_EULERIAN_TRAIL_HPP
#define CP_PRINT_EULERIAN_TRAIL_HPP
#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
enum class EulerianKind { directed, undirected };
struct EulerianTrail { std::vector<std::size_t> vertices, edges; };

inline std::optional<EulerianTrail> eulerian_trail(
    std::size_t n, const std::vector<std::pair<std::size_t, std::size_t>>& edges,
    EulerianKind kind) {
    using Step = std::pair<std::size_t, std::size_t>;
    if (n == 0) return std::nullopt;
    if (edges.empty()) return EulerianTrail{{0}, {}};
    bool directed = kind == EulerianKind::directed;
    std::vector<std::vector<Step>> graph(n);
    std::vector<int> balance(n);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        auto [u, v] = edges[i];
        graph[u].emplace_back(v, i);
        if (directed) { ++balance[u]; --balance[v]; }
        else graph[v].emplace_back(u, i);
    }
    std::size_t start = n, first = n, last = n;
    for (std::size_t v = 0; v < n; ++v) {
        if (start == n && !graph[v].empty()) start = v;
        if (!directed && graph[v].size() % 2) balance[v] = first == n ? 1 : -1;
        if (balance[v] == 1 && first == n) first = v;
        else if (balance[v] == -1 && last == n) last = v;
        else if (balance[v]) return std::nullopt;
    }
    if ((first == n) != (last == n)) return std::nullopt;
    std::vector<Step> stack{{first == n ? start : first, edges.size()}};
    std::vector<bool> used(edges.size());
    std::vector<std::size_t> cursor(n);
    EulerianTrail trail;
    while (!stack.empty()) {
        auto [v, incoming] = stack.back();
        auto& i = cursor[v];
        while (i < graph[v].size() && used[graph[v][i].second]) ++i;
        if (i < graph[v].size()) {
            auto step = graph[v][i++];
            used[step.second] = true;
            stack.push_back(step);
        } else {
            trail.vertices.push_back(v);
            if (incoming != edges.size()) trail.edges.push_back(incoming);
            stack.pop_back();
        }
    }
    if (trail.edges.size() != edges.size()) return std::nullopt;
    std::reverse(trail.vertices.begin(), trail.vertices.end());
    std::reverse(trail.edges.begin(), trail.edges.end());
    return trail;
}
} // namespace cp
#endif
