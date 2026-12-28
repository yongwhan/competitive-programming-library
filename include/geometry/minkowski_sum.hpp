// SPDX-License-Identifier: MIT
#ifndef CP_MINKOWSKI_SUM_HPP
#define CP_MINKOWSKI_SUM_HPP
#include <algorithm>
#include <cstddef>
#include <tuple>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {
inline std::vector<Point> minkowski_sum(std::vector<Point> a, std::vector<Point> b) {
    if (a.empty() || b.empty()) return {};
    auto start = [](std::vector<Point>& p) {
        auto low = std::min_element(p.begin(),p.end(),[](Point u, Point v) {
            return std::tie(u.y,u.x) < std::tie(v.y,v.x);
        });
        std::rotate(p.begin(),low,p.end());
    };
    start(a);
    start(b);
    auto edge = [](const std::vector<Point>& p, std::size_t i) -> Point {
        const auto u = p[i], v = p[(i+1)%p.size()];
        return {v.x-u.x,v.y-u.y};
    };
    auto lower = [](Point p) { return p.y < 0 || (!p.y && p.x < 0); };
    auto compare = [&](Point u, Point v) {
        if (lower(u) != lower(v)) return lower(u) ? 1 : -1;
        const auto det = __int128_t(u.x)*v.y-__int128_t(u.y)*v.x;
        return (det < 0)-(det > 0);
    };
    const auto n = a.size() == 1 ? 0 : a.size(), m = b.size() == 1 ? 0 : b.size();
    std::size_t i = 0, j = 0;
    std::vector<Point> sum;
    do {
        const auto u = a[i%a.size()], v = b[j%b.size()];
        sum.push_back({u.x+v.x,u.y+v.y});
        const int order = i == n ? 1 : j == m ? -1 : compare(edge(a,i),edge(b,j));
        if (i < n && order <= 0) ++i;
        if (j < m && order >= 0) ++j;
    } while (i < n || j < m);
    return sum;
}
} // namespace cp
#endif
