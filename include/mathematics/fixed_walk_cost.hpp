// SPDX-License-Identifier: MIT
#ifndef CP_FIXED_WALK_COST_HPP
#define CP_FIXED_WALK_COST_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

inline constexpr std::int64_t fixed_walk_inf = 2'000'000'000'000'000'000;
using WalkCostMatrix = std::vector<std::vector<std::int64_t>>;

namespace walk_cost_detail {

inline std::vector<std::int64_t> extend(const std::vector<std::int64_t>& distance, const WalkCostMatrix& graph) {
    std::vector<std::int64_t> result(distance.size(), fixed_walk_inf);
    for (std::size_t k = 0; k < distance.size(); ++k) {
        if (distance[k] == fixed_walk_inf) continue;
        for (std::size_t j = 0; j < distance.size(); ++j) {
            result[j] = std::min(result[j], distance[k] + graph[k][j]);
        }
    }
    return result;
}

}  // namespace walk_cost_detail

// Minimum costs for walks with exactly k edges from start. Use fixed_walk_inf
// for missing edges and keep all finite walk costs in [0, fixed_walk_inf).
inline std::vector<std::int64_t> fixed_walk_costs(WalkCostMatrix graph, std::size_t start,
                                                 std::uint64_t k) {
    std::vector<std::int64_t> distance(graph.size(), fixed_walk_inf);
    distance[start] = 0;
    while (k) {
        if (k % 2) distance = walk_cost_detail::extend(distance, graph);
        k /= 2;
        if (k) {
            WalkCostMatrix squared(graph.size());
            for (std::size_t i = 0; i < graph.size(); ++i) squared[i] = walk_cost_detail::extend(graph[i], graph);
            graph.swap(squared);
        }
    }
    return distance;
}

}  // namespace cp
#endif
