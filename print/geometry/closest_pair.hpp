// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CLOSEST_PAIR_HPP
#define CP_PRINT_CLOSEST_PAIR_HPP
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {
struct ClosestPair {
    std::size_t first, second;
    std::int64_t squared_distance;
};

inline std::optional<ClosestPair> closest_pair(const std::vector<Point>& p) {
    if (p.size() < 2) return std::nullopt;
    auto distance = [&](std::size_t a, std::size_t b) {
        auto x = p[a].x - p[b].x, y = p[a].y - p[b].y;
        return x*x + y*y;
    };
    ClosestPair best{0, 1, distance(0, 1)};
    if (!best.squared_distance) return best;
    std::vector<std::size_t> order(p.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) { return p[a] < p[b]; });
    std::set<std::pair<std::int64_t, std::size_t>> strip;
    std::size_t left = 0;
    for (auto id : order) {
        auto [x,y] = p[id];
        auto radius = static_cast<std::int64_t>(std::sqrt(static_cast<long double>(best.squared_distance)));
        if (radius*radius < best.squared_distance) ++radius;
        while (left < p.size() && x-p[order[left]].x > radius) {
            auto old = order[left++];
            strip.erase({p[old].y,old});
        }
        auto it = strip.lower_bound({y-radius,0});
        for (; it != strip.end() && it->first <= y+radius; ++it) {
            auto j = it->second;
            auto squared = distance(id,j);
            if (squared < best.squared_distance) {
                best = {std::min(id,j),std::max(id,j),squared};
                if (!squared) return best;
            }
        }
        strip.emplace(y,id);
    }
    return best;
}
} // namespace cp
#endif
