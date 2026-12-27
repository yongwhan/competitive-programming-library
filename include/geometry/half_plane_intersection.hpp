// SPDX-License-Identifier: MIT
#ifndef CP_HALF_PLANE_INTERSECTION_HPP
#define CP_HALF_PLANE_INTERSECTION_HPP
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <deque>
#include <vector>

#include "geometry/circle_intersection.hpp"

namespace cp {
struct HalfPlane { CirclePoint p, dir; };

inline std::vector<CirclePoint> half_plane_intersection(
    std::vector<HalfPlane> planes, long double bound, long double eps = 1e-12L) {
    if (bound <= 0) return {};
    planes.insert(planes.end(), {
        {{-bound,-bound},{1,0}}, {{bound,-bound},{0,1}},
        {{bound,bound},{-1,0}}, {{-bound,bound},{0,-1}}
    });
    auto cross = [](CirclePoint a, CirclePoint b) { return a.x*b.y-a.y*b.x; };
    auto side = [&](HalfPlane a, CirclePoint p) {
        return cross(a.dir,{p.x-a.p.x,p.y-a.p.y});
    };
    auto lower = [](CirclePoint d) { return d.y < 0 || (!d.y && d.x < 0); };
    std::sort(planes.begin(),planes.end(),[&](HalfPlane a, HalfPlane b) {
        if (lower(a.dir) != lower(b.dir)) return lower(a.dir) < lower(b.dir);
        const auto det = cross(a.dir,b.dir);
        return det ? det > 0 : side(a,b.p) < 0;
    });
    auto meet = [&](HalfPlane a, HalfPlane b) {
        const auto t = -side(b,a.p)/cross(b.dir,a.dir);
        return CirclePoint{a.p.x+a.dir.x*t,a.p.y+a.dir.y*t};
    };
    auto outside = [&](HalfPlane a, CirclePoint p) {
        return side(a,p) < -eps*std::hypot(a.dir.x,a.dir.y);
    };
    std::deque<HalfPlane> q;
    for (auto h : planes) {
        while (q.size() > 1 && outside(h,meet(q[q.size()-2],q.back()))) q.pop_back();
        while (q.size() > 1 && outside(h,meet(q[0],q[1]))) q.pop_front();
        if (!q.empty() && !cross(q.back().dir,h.dir)) {
            if (lower(q.back().dir) != lower(h.dir)) return {};
            continue;
        }
        q.push_back(h);
    }
    while (q.size() > 2 && outside(q.front(),meet(q[q.size()-2],q.back()))) q.pop_back();
    while (q.size() > 2 && outside(q.back(),meet(q[0],q[1]))) q.pop_front();
    if (q.size() < 3 || !cross(q.back().dir,q.front().dir)) return {};
    std::vector<CirclePoint> p;
    for (std::size_t i = 0; i < q.size(); ++i) p.push_back(meet(q[i],q[(i+1)%q.size()]));
    long double area = 0;
    for (std::size_t i = 2; i < p.size(); ++i)
        area += cross({p[i-1].x-p[0].x,p[i-1].y-p[0].y},{p[i].x-p[0].x,p[i].y-p[0].y});
    if (area <= 0) return {};
    return p;
}
} // namespace cp
#endif
