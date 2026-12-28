// SPDX-License-Identifier: MIT
#ifndef CP_EDGE_INDEXED_CYCLE_HPP
#define CP_EDGE_INDEXED_CYCLE_HPP

#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

struct EdgeIndexedCycle {
    // edge_ids[i] connects vertices[i] to vertices[(i+1) % vertices.size()].
    std::vector<std::size_t> vertices;
    std::vector<std::size_t> edge_ids;
};

// Edges are numbered by input order. Self-loops and parallel edges are allowed.
inline std::optional<EdgeIndexedCycle> find_edge_indexed_cycle(
        std::size_t vertex_count, const std::vector<std::pair<std::size_t, std::size_t>>& edges,
        bool directed) {
    std::vector<std::vector<std::size_t>> adjacent(vertex_count);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        const auto [from, to] = edges[id];
        assert(from < vertex_count && to < vertex_count);
        adjacent[from].push_back(id);
        if (!directed) adjacent[to].push_back(id);
    }

    struct Frame {
        std::size_t vertex;
        std::size_t incoming;
        std::size_t next = 0;
    };
    const auto inactive = vertex_count;
    std::vector<std::size_t> depth(vertex_count, inactive);
    std::vector<bool> visited(vertex_count);
    std::vector<Frame> path;
    for (std::size_t root = 0; root < vertex_count; ++root) {
        if (visited[root]) continue;
        visited[root] = true;
        depth[root] = 0;
        path.push_back({root, edges.size()});
        while (!path.empty()) {
            auto& frame = path.back();
            if (frame.next == adjacent[frame.vertex].size()) {
                depth[frame.vertex] = inactive;
                path.pop_back();
                continue;
            }
            const auto id = adjacent[frame.vertex][frame.next++];
            if (!directed && id == frame.incoming) continue;
            const auto [a, b] = edges[id];
            const auto to = a == frame.vertex ? b : a;
            if (depth[to] != inactive) {
                EdgeIndexedCycle cycle;
                for (auto i = depth[to]; i < path.size(); ++i) {
                    cycle.vertices.push_back(path[i].vertex);
                    if (i != depth[to]) cycle.edge_ids.push_back(path[i].incoming);
                }
                cycle.edge_ids.push_back(id);
                return cycle;
            }
            if (!visited[to]) {
                visited[to] = true;
                depth[to] = path.size();
                path.push_back({to, id});
            }
        }
    }
    return std::nullopt;
}

}  // namespace cp
#endif
