// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CLOSEST_PAIR_HPP
#define CP_PRINT_CLOSEST_PAIR_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "geometry/integer_point.hpp"

namespace cp {
using std::sort;
using std::int64_t;
using std::optional;
using std::size_t;
using std::vector;

struct ClosestPair {
    size_t first, second;
    int64_t squared_distance;
};

inline optional<ClosestPair> closest_pair(const vector<Point>& p) {
    if (p.size() < 2) return std::nullopt;
    auto points = p;
    sort(CP_ALL(points));
    auto a = points[0], b = points[1];
    auto distance = squared_distance(a,b);
    std::set<Point> strip;
    size_t first = 0;
    for (auto q : points) {
        if (!distance) break;
        auto [x,y] = q;
        auto radius = 1+int64_t(std::sqrt(static_cast<long double>(distance)));
        while (x-points[first].x >= radius) {
            auto old = points[first++];
            strip.erase({old.y,old.x});
        }
        for (auto it = strip.lower_bound({y-radius,0});
             it != strip.end() && it->x < y+radius; ++it) {
            Point other{it->y,it->x};
            auto d = squared_distance(q,other);
            if (d < distance) { a = q; b = other; distance = d; }
        }
        strip.insert({y,x});
    }
    auto i = std::find(CP_ALL(p),a);
    auto j = std::find(a == b ? i+1 : p.begin(),p.end(),b);
    auto [lo,hi] = std::minmax(i,j);
    return ClosestPair{size_t(lo-p.begin()),size_t(hi-p.begin()),distance};
}
} // namespace cp
#endif
