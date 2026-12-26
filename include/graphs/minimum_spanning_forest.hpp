// SPDX-License-Identifier: MIT
#ifndef CP_MINIMUM_SPANNING_FOREST_HPP
#define CP_MINIMUM_SPANNING_FOREST_HPP

#include "data-structures/disjoint_set.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

namespace cp {

struct UndirectedWeightedEdge {
    std::size_t first;
    std::size_t second;
    std::int64_t weight;
};

struct SpanningForest {
    std::size_t components;
    std::vector<std::size_t> edge_indices;
};

// Returns edges in input-index order among equal weights. Sum weights in the caller's chosen type.
inline SpanningForest minimum_spanning_forest(
    std::size_t vertices, const std::vector<UndirectedWeightedEdge>& edges) {
    std::vector<std::size_t> order(edges.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        if (edges[a].weight == edges[b].weight) {
            return a < b;
        }
        return edges[a].weight < edges[b].weight;
    });

    DisjointSet sets(vertices);
    SpanningForest result{vertices, {}};
    for (const auto index : order) {
        const auto& edge = edges[index];
        assert(edge.first < vertices && edge.second < vertices);
        if (sets.unite(edge.first, edge.second)) {
            result.edge_indices.push_back(index);
            --result.components;
        }
    }
    return result;
}

}  // namespace cp
#endif
