// SPDX-License-Identifier: MIT
#ifndef CP_POLYGON_UNION_AREA_HPP
#define CP_POLYGON_UNION_AREA_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {
inline long double polygon_union_area(const std::vector<std::vector<Point>>& polygons) {
    if (polygons.empty()) return 0;
    const auto origin = polygons.front().front();
    long double twice_area = 0;
    std::vector<std::pair<long double,int>> events;
    for (std::size_t i = 0; i < polygons.size(); ++i) {
        const auto& p = polygons[i];
        for (std::size_t k = 0; k < p.size(); ++k) {
            const auto a = p[k], b = p[(k+1)%p.size()];
            events = {{0,0},{1,0}};
            auto add = [&](long double t, int delta) {
                events.emplace_back(std::clamp(t,0.L,1.L),delta);
            };
            auto parameter = [&](Point q) {
                if (a.x != b.x) return static_cast<long double>(q.x-a.x)/(b.x-a.x);
                return static_cast<long double>(q.y-a.y)/(b.y-a.y);
            };
            for (std::size_t j = 0; j < polygons.size(); ++j) if (j != i) {
                const auto& q = polygons[j];
                for (std::size_t l = 0; l < q.size(); ++l) {
                    const auto c = q[l], d = q[(l+1)%q.size()];
                    const auto u = orientation(a,b,c), v = orientation(a,b,d);
                    if ((u < 0) != (v < 0)) {
                        const auto x = orientation(c,d,a), y = orientation(c,d,b);
                        add(x/(x-static_cast<long double>(y)),u < 0 ? -1 : 1);
                    } else if (!u && !v && j < i) {
                        const auto x = parameter(c), y = parameter(d);
                        if (x < y) { add(x,1); add(y,-1); }
                    }
                }
            }
            std::sort(events.begin(),events.end());
            long double start = 0, exposed = 0;
            int coverage = 0;
            for (auto [t,delta] : events) {
                if (!coverage) exposed += t-start;
                coverage += delta;
                start = t;
            }
            twice_area += exposed*orientation(origin,a,b);
        }
    }
    return std::max(0.L,twice_area/2);
}
} // namespace cp
#endif
