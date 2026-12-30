// SPDX-License-Identifier: MIT
#ifndef CP_MANHATTAN_SPANNING_TREE_HPP
#define CP_MANHATTAN_SPANNING_TREE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>

#include "geometry/integer_point.hpp"
#include "graphs/minimum_spanning_forest.hpp"

namespace cp {
namespace detail {

inline void add_manhattan_octant_edges(
    const std::vector<Point>& points, const std::vector<std::size_t>& vertices,
    bool swap_axes, int x_sign, std::vector<UndirectedWeightedEdge>& edges) {
    struct SweepPoint {
        std::int64_t x, y;
        std::size_t vertex;
    };
    std::vector<SweepPoint> sweep;
    std::vector<std::int64_t> keys;
    sweep.reserve(vertices.size());
    keys.reserve(vertices.size());
    for (const auto vertex : vertices) {
        const auto point = points[vertex];
        const auto x = x_sign * (swap_axes ? point.y : point.x);
        const auto y = swap_axes ? point.x : point.y;
        sweep.push_back({x, y, vertex});
        keys.push_back(x - y);
    }
    std::sort(sweep.begin(), sweep.end(), [](const auto& a, const auto& b) {
        return std::tie(a.x, a.y, a.vertex) > std::tie(b.x, b.y, b.vertex);
    });
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());

    using Candidate = std::pair<std::int64_t, std::size_t>;
    const Candidate empty{std::numeric_limits<std::int64_t>::max(), points.size()};
    std::vector<Candidate> minimum(keys.size(), empty);
    std::vector<std::size_t> rank;
    rank.reserve(sweep.size());
    for (const auto point : sweep) {
        rank.push_back(static_cast<std::size_t>(
            std::lower_bound(keys.begin(), keys.end(), point.x - point.y) - keys.begin()));
    }
    // The eight half-open octants partition directions, including their boundary rays.
    const bool include_vertical = (swap_axes ? -1 : 1) * x_sign == 1;
    for (std::size_t begin = 0; begin < sweep.size();) {
        std::size_t end = begin + 1;
        // With strict x, query the whole equal-x group before inserting any member.
        while (!include_vertical && end < sweep.size() && sweep[end].x == sweep[begin].x) {
            ++end;
        }
        for (auto i = begin; i < end; ++i) {
            auto best = empty;
            for (auto count = rank[i] + !include_vertical; count != 0; count &= count - 1) {
                best = std::min(best, minimum[count - 1]);
            }
            const auto point = sweep[i];
            if (best != empty) {
                edges.push_back({point.vertex, best.second, best.first - (point.x + point.y)});
            }
        }
        for (auto i = begin; i < end; ++i) {
            const auto point = sweep[i];
            const Candidate value{point.x + point.y, point.vertex};
            for (auto j = rank[i]; j < minimum.size(); j |= j + 1) {
                minimum[j] = std::min(minimum[j], value);
            }
        }
        begin = end;
    }
}

}  // namespace detail

// Edges of an MST in the complete Manhattan graph on the original point indices.
inline std::vector<UndirectedWeightedEdge> manhattan_spanning_tree(const std::vector<Point>& points) {
    if (points.size() < 2) {
        return {};
    }
    std::vector<std::size_t> order(points.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) {
        if (points[a] == points[b]) {
            return a < b;
        }
        return points[a] < points[b];
    });
    std::vector<std::size_t> distinct;
    distinct.reserve(points.size());
    std::vector<UndirectedWeightedEdge> candidates;
    for (const auto vertex : order) {
        if (!distinct.empty() && points[distinct.back()] == points[vertex]) {
            candidates.push_back({distinct.back(), vertex, 0});
        } else {
            distinct.push_back(vertex);
        }
    }
    // Orient each undirected edge into one of four representatives of opposite octants.
    candidates.reserve(candidates.size() + 4 * distinct.size());
    for (const bool swap_axes : {false, true}) {
        for (const int x_sign : {-1, 1}) {
            detail::add_manhattan_octant_edges(points, distinct, swap_axes, x_sign, candidates);
        }
    }
    const auto forest = minimum_spanning_forest(points.size(), candidates);
    assert(forest.components == 1);
    std::vector<UndirectedWeightedEdge> result;
    result.reserve(forest.edge_indices.size());
    for (const auto edge : forest.edge_indices) {
        result.push_back(candidates[edge]);
    }
    return result;
}

}  // namespace cp
#endif
