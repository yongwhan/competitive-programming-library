// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CLOSEST_PAIR_HPP
#define CP_PRINT_CLOSEST_PAIR_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "geometry/integer_point.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using std::pair;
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
    auto n = p.size();
    if (n < 2) return {};
    Indices order(n);
    std::iota(CP_ALL(order),size_t{0});
    sort(CP_ALL(order),[&](auto i, auto j) { return p[i] < p[j]; });
    std::set<pair<int64_t,size_t>> strip;
    ClosestPair out{order[0],order[1],squared_distance(p[order[0]],p[order[1]])};
    size_t first = 0;
    for (auto i : order) {
        if (!out.squared_distance) break;
        auto [x,y] = p[i];
        auto r = 1+int64_t(std::sqrt(static_cast<long double>(out.squared_distance)));
        while (x-p[order[first]].x >= r) {
            auto j = order[first++];
            strip.erase({p[j].y,j});
        }
        for (auto it = strip.lower_bound({y-r,0}); it != strip.end() && it->first < y+r; ++it) {
            auto j = it->second;
            auto d = squared_distance(p[i],p[j]);
            if (d < out.squared_distance) out = {i,j,d};
        }
        strip.emplace(y,i);
    }
    if (out.first > out.second) std::swap(out.first,out.second);
    return out;
}
} // namespace cp
#endif
