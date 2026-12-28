// SPDX-License-Identifier: MIT
#ifndef CP_BIPARTITE_COLORING_HPP
#define CP_BIPARTITE_COLORING_HPP

#include <cassert>
#include <cstddef>
#include <optional>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {

// Undirected adjacency list. Returns colors 0 and 1 or nullopt for an odd cycle.
inline std::optional<std::vector<int>> bipartite_coloring(const AdjacencyList& graph) {
    std::vector<int> color(graph.size(), -1);
    std::vector<std::size_t> queue;
    for (std::size_t root = 0; root < graph.size(); ++root) {
        if (color[root] != -1) {
            continue;
        }
        color[root] = 0;
        queue.clear();
        queue.push_back(root);
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto vertex = queue[i];
            for (const auto to : graph[vertex]) {
                assert(to < graph.size());
                if (color[to] == -1) {
                    color[to] = 1 - color[vertex];
                    queue.push_back(to);
                } else if (color[to] == color[vertex]) {
                    return std::nullopt;
                }
            }
        }
    }
    return color;
}

}  // namespace cp

#endif
