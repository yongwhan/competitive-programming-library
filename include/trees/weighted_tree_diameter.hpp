// SPDX-License-Identifier: MIT
#ifndef CP_WEIGHTED_TREE_DIAMETER_HPP
#define CP_WEIGHTED_TREE_DIAMETER_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "graphs/shortest_paths.hpp"

namespace cp {

struct WeightedTreeDiameter {
    std::uint64_t length;
    std::vector<std::size_t> path;
};

// Each undirected edge appears in both directions. Weights are nonnegative
// and path lengths must fit uint64_t. An empty tree produces an empty path.
inline WeightedTreeDiameter weighted_tree_diameter(const std::vector<std::vector<WeightedEdge>>& tree) {
    const auto n = tree.size();
    if (n == 0) return {0, {}};

    std::vector<std::size_t> parent(n), pending;
    std::vector<std::uint64_t> distance(n);
    const auto farthest_from = [&](std::size_t start) {
        auto farthest = start;
        distance[start] = 0;
        parent[start] = start;
        pending.push_back(start);
        while (!pending.empty()) {
            const auto vertex = pending.back();
            pending.pop_back();
            if (distance[vertex] > distance[farthest]) farthest = vertex;
            for (const auto& edge : tree[vertex]) {
                if (edge.to == parent[vertex]) continue;
                parent[edge.to] = vertex;
                distance[edge.to] = distance[vertex] + edge.weight;
                pending.push_back(edge.to);
            }
        }
        return farthest;
    };

    const auto first = farthest_from(0);
    const auto second = farthest_from(first);
    WeightedTreeDiameter result{distance[second], {second}};
    while (result.path.back() != first) {
        result.path.push_back(parent[result.path.back()]);
    }
    std::reverse(result.path.begin(), result.path.end());
    return result;
}

}  // namespace cp
#endif
