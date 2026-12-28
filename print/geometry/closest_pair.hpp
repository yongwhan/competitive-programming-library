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
using std::int64_t;
using std::optional;
using std::pair;
using std::size_t;
using std::vector;

struct ClosestPair {
    size_t first, second;
    int64_t squared_distance;
};

inline optional<ClosestPair> closest_pair(const vector<Point>& p) {
    if (p.size() < 2) return std::nullopt;
    ClosestPair best{0,1,squared_distance(p[0],p[1])};
    if (!best.squared_distance) return best;
    vector<size_t> order(p.size());
    std::iota(order.begin(), order.end(), size_t{0});
    std::sort(order.begin(), order.end(), [&](auto a, auto b) { return p[a] < p[b]; });
    std::set<pair<int64_t, size_t>> strip;
    size_t left = 0;
    for (auto id : order) {
        auto [x,y] = p[id];
        auto radius = static_cast<int64_t>(std::sqrt(static_cast<long double>(best.squared_distance)));
        if (radius*radius < best.squared_distance) ++radius;
        while (left < p.size() && x-p[order[left]].x > radius) {
            auto old = order[left++];
            strip.erase({p[old].y,old});
        }
        auto it = strip.lower_bound({y-radius,0});
        for (; it != strip.end() && it->first <= y+radius; ++it) {
            auto j = it->second;
            auto squared = squared_distance(p[id],p[j]);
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
