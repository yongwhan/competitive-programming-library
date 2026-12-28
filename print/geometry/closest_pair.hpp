// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_CLOSEST_PAIR_HPP
#define CP_PRINT_CLOSEST_PAIR_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>
#include "geometry/closest_points.hpp"

namespace cp {
using std::int64_t;
using std::minmax;
using std::optional;
using std::size_t;
using std::vector;

struct ClosestPair { size_t first, second; int64_t squared_distance; };

inline optional<ClosestPair> closest_pair(const vector<Point>& p) {
    if (p.size() < 2) return {};
    auto [a,b] = closest_points(p);
    auto i = std::find(CP_ALL(p),a);
    auto j = std::find(a == b ? i+1 : p.begin(),p.end(),b);
    auto [lo,hi] = minmax({size_t(i-p.begin()),size_t(j-p.begin())});
    return ClosestPair{lo,hi,squared_distance(a,b)};
}
} // namespace cp
#endif
