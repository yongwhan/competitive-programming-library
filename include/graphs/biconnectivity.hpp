// SPDX-License-Identifier: MIT
#ifndef CP_BICONNECTIVITY_HPP
#define CP_BICONNECTIVITY_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <limits>
#include <utility>
#include <vector>

namespace cp {

struct Biconnectivity {
    std::vector<std::vector<std::size_t>> vertex_blocks;
    std::vector<bool> articulation;
    std::vector<bool> bridge;
    std::vector<std::vector<std::size_t>> edge_components;
};

// Undirected edges are keyed by their input index, so parallel edges are distinct.
// Self-loops have no effect on the decomposition and are never bridges.
inline Biconnectivity biconnectivity(
    std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
    Biconnectivity result{{}, std::vector<bool>(vertices), std::vector<bool>(edges.size()), {}};
    std::vector<std::vector<std::size_t>> incident(vertices);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        const auto [a, b] = edges[id];
        assert(a < vertices && b < vertices);
        if (a != b) {
            incident[a].push_back(id);
            incident[b].push_back(id);
        }
    }
    const auto neighbor = [&](std::size_t edge, std::size_t from) {
        const auto [a, b] = edges[edge];
        return a == from ? b : a;
    };

    struct Frame {
        std::size_t vertex;
        std::size_t incoming;
        std::size_t next = 0;
        std::size_t children = 0;
    };
    std::vector<std::size_t> entry(vertices, vertices);
    std::vector<std::size_t> low(vertices);
    // A non-loop edge can finish at most one vertex block.
    std::vector<std::size_t> last_block(vertices, std::numeric_limits<std::size_t>::max());
    std::vector<std::size_t> block_edges;
    std::vector<Frame> dfs;
    std::size_t time = 0;

    for (std::size_t root = 0; root < vertices; ++root) {
        if (entry[root] != vertices) {
            continue;
        }
        entry[root] = low[root] = time++;
        dfs.push_back({root, edges.size()});
        while (!dfs.empty()) {
            auto& frame = dfs.back();
            const auto vertex = frame.vertex;
            if (frame.next < incident[vertex].size()) {
                const auto edge = incident[vertex][frame.next++];
                if (edge == frame.incoming) {
                    continue;
                }
                const auto to = neighbor(edge, vertex);
                if (entry[to] == vertices) {
                    ++frame.children;
                    entry[to] = low[to] = time++;
                    block_edges.push_back(edge);
                    dfs.push_back({to, edge});
                } else if (entry[to] < entry[vertex]) {
                    low[vertex] = std::min(low[vertex], entry[to]);
                    block_edges.push_back(edge);
                }
                continue;
            }

            const auto incoming = frame.incoming;
            if (incoming == edges.size()) {
                result.articulation[vertex] = frame.children > 1;
                if (frame.children == 0) {
                    result.vertex_blocks.push_back({vertex});
                }
                dfs.pop_back();
                continue;
            }
            dfs.pop_back();
            const auto parent = dfs.back().vertex;
            low[parent] = std::min(low[parent], low[vertex]);
            result.bridge[incoming] = low[vertex] > entry[parent];
            if (low[vertex] >= entry[parent]) {
                if (dfs.back().incoming != edges.size()) {
                    result.articulation[parent] = true;
                }
                const auto block_id = result.vertex_blocks.size();
                auto& block = result.vertex_blocks.emplace_back();
                std::size_t edge;
                do {
                    edge = block_edges.back();
                    block_edges.pop_back();
                    const auto [a, b] = edges[edge];
                    for (const auto endpoint : {a, b}) {
                        if (last_block[endpoint] != block_id) {
                            last_block[endpoint] = block_id;
                            block.push_back(endpoint);
                        }
                    }
                } while (edge != incoming);
            }
        }
    }

    std::vector<bool> seen(vertices);
    for (std::size_t start = 0; start < vertices; ++start) {
        if (seen[start]) {
            continue;
        }
        auto& component = result.edge_components.emplace_back(1, start);
        seen[start] = true;
        for (std::size_t i = 0; i < component.size(); ++i) {
            const auto vertex = component[i];
            for (const auto edge : incident[vertex]) {
                const auto to = neighbor(edge, vertex);
                if (!result.bridge[edge] && !seen[to]) {
                    seen[to] = true;
                    component.push_back(to);
                }
            }
        }
    }
    return result;
}

}  // namespace cp
#endif
