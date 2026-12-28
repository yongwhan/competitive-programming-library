// SPDX-License-Identifier: MIT
#ifndef CP_VERTEX_BICONNECTED_BLOCKS_HPP
#define CP_VERTEX_BICONNECTED_BLOCKS_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
#include "graphs/vertex_blocks.hpp"

namespace cp {
template<class Graph>
std::vector<Indices> vertex_biconnected_blocks(
    const Graph& graph, std::vector<bool>* bridge = nullptr) {
    auto blocks = vertex_blocks(graph);
    if (!bridge) return blocks;

    std::fill(bridge->begin(),bridge->end(),false);
    for (const auto& block : blocks) if (block.size() == 2) {
        auto a = block[0], b = block[1];
        // Two-vertex blocks form a forest. Scanning the smaller
        // adjacency list costs at most one child list per forest edge.
        if (graph[a].size() > graph[b].size()) std::swap(a,b);
        auto edge = bridge->size();
        for (auto [v,id] : graph[a]) if (std::size_t(v) == b) {
            if (edge != bridge->size()) {
                edge = bridge->size();
                break;
            }
            edge = id;
        }
        if (edge != bridge->size()) (*bridge)[edge] = true;
    }
    return blocks;
}
} // namespace cp
#endif
