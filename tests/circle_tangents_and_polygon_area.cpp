// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cmath>
#include <random>
#include <vector>

#include "geometry/circle_polygon_area.hpp"
#include "geometry/circle_tangents.hpp"

namespace {

bool near(long double a, long double b, long double eps = 1e-9L) {
    return std::abs(a-b) <= eps * std::max({1.L,std::abs(a),std::abs(b)});
}

void test_circle_tangents() {
    using cp::circle_tangents;
    assert(circle_tangents({{0,0},3},{{0,0},3}).coincident);
    assert(circle_tangents({{0,0},3},{{0,0},2}).lines.empty());
    assert(circle_tangents({{0,0},3},{{1,0},0}).lines.empty());
    const auto touch = circle_tangents({{0,0},3},{{3,0},0});
    assert(touch.lines.size() == 1);
    assert(touch.lines.front().normal.x == 1 && touch.lines.front().normal.y == 0);

    std::mt19937 rng(71022);
    for (int trial = 0; trial < 6000; ++trial) {
        const int x = int(rng()%25)-12, y = int(rng()%25)-12;
        const int r = 1+rng()%15, s = rng()%15;
        const int d2 = x*x+y*y, diff2 = (r-s)*(r-s), sum2 = (r+s)*(r+s);
        auto family = [&](int limit) { return d2 == limit ? 1 : d2 > limit ? 2 : 0; };
        const auto result = circle_tangents({{0,0},r*1.L},{{x*1.L,y*1.L},s*1.L});
        if (!d2) {
            assert(result.coincident == (r == s) && result.lines.empty());
            continue;
        }
        const int outer = family(diff2), inner = s ? family(sum2) : 0;
        assert(!result.coincident && int(result.lines.size()) == outer+inner);
        int inner_found = 0;
        for (const auto& t : result.lines) {
            inner_found += t.inner;
            const auto [u,v] = t.normal;
            assert(near(u*u+v*v, 1));
            assert(near(t.first.x, r*u) && near(t.first.y, r*v));
            assert(near(t.second.x-x, (t.inner ? -s : s)*u));
            assert(near(t.second.y-y, (t.inner ? -s : s)*v));
            assert(near((t.second.x-t.first.x)*u+(t.second.y-t.first.y)*v, 0));
        }
        assert(inner_found == inner);
    }
}

std::vector<cp::CirclePoint> rectangle(long double lx, long double ly, long double rx, long double ry) {
    return {{lx,ly},{rx,ly},{rx,ry},{lx,ry}};
}

void test_circle_polygon_area() {
    using cp::circle_polygon_intersection_area;
    constexpr cp::Circle unit{{0,0},1};
    const auto pi = std::acos(-1.L);
    assert(near(circle_polygon_intersection_area(unit,rectangle(-2,-2,2,2)), pi));
    assert(near(circle_polygon_intersection_area(unit,rectangle(0,-2,2,2)), pi/2));
    assert(near(circle_polygon_intersection_area(unit,rectangle(0,0,2,2)), pi/4));
    assert(near(circle_polygon_intersection_area(unit,rectangle(.5L,-2,2,2)), pi/3-std::sqrt(3.L)/4));
    assert(near(circle_polygon_intersection_area(unit,rectangle(1,-2,3,2)), 0));
    assert(near(circle_polygon_intersection_area({{0,0},0},rectangle(-2,-2,2,2)), 0));
    assert(near(circle_polygon_intersection_area(unit,{{0,0},{1,0}}), 0));
    const std::vector<cp::CirclePoint> concave{{0,0},{2,0},{2,1},{1,1},{1,2},{0,2},{0,0}};
    assert(near(circle_polygon_intersection_area({{1,1},8},concave), 3));

    std::mt19937 rng(1137);
    auto value = [&] { return (int(rng()%41)-20)/10.L; };
    for (int trial = 0; trial < 180; ++trial) {
        auto lx = value(), ly = value(), rx = value(), ry = value();
        if (rx < lx) std::swap(lx,rx);
        if (ry < ly) std::swap(ly,ry);
        auto p = rectangle(lx,ly,rx,ry);
        const auto area = circle_polygon_intersection_area(unit,p);
        std::reverse(p.begin(),p.end());
        assert(near(area,circle_polygon_intersection_area(unit,p)));
        for (auto& point : p) {
            point.x = 7+4*point.x;
            point.y = -5+4*point.y;
        }
        assert(near(area*16,circle_polygon_intersection_area({{7,-5},4},p)));

        // Numerically integrate the vertical intersection with the rectangle.
        long double oracle = 0;
        const auto left = std::max(-1.L,lx), right = std::min(1.L,rx);
        if (left < right) {
            constexpr int samples = 16384;
            const auto step = (right-left)/samples;
            for (int i = 0; i < samples; ++i) {
                const auto x = left+(i+.5L)*step;
                const auto y = std::sqrt(1-x*x);
                oracle += std::max(0.L,std::min(ry,y)-std::max(ly,-y))*step;
            }
        }
        assert(near(area,oracle,1e-5L));
    }
}

} // namespace

int main() {
    test_circle_tangents();
    test_circle_polygon_area();
}
