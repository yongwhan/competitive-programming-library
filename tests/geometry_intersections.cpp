// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <random>
#include <vector>

#include "geometry/circle_intersection.hpp"
#include "geometry/line_hull_intersection.hpp"

namespace {

void test_line_hull_intersections() {
    using Kind = cp::LineHullKind;
    constexpr auto b = 1'000'000'000LL;
    const cp::LineHull mixed_start({{b,b},{-b,b},{-b,-b},{b,-b}});
    const auto horizontal = mixed_start.intersect({-b,0},{b,0});
    assert(horizontal.kind == Kind::crossing);
    assert(mixed_start.vertices()[horizontal.first].x == b);
    assert(mixed_start.vertices()[horizontal.second].x == -b);
    assert(mixed_start.intersect({-b,b},{b,b}).kind == Kind::overlap);
    assert(mixed_start.intersect({-b,-b},{b,b}).kind == Kind::crossing);
    const cp::LineHull triangle({{0,0},{6,0},{2,4}});
    assert(triangle.intersect({0,4},{5,4}).kind == Kind::tangent);
    assert(triangle.intersect({5,5},{0,5}).whole_left);
    assert(triangle.intersect({0,5},{5,5}).kind == Kind::disjoint);

    std::mt19937 random(313651);
    auto point = [&] { return cp::Point{int(random()%45)-22,int(random()%45)-22}; };
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<cp::Point> points;
        for (int i = 0; i < 25; ++i) points.push_back(point());
        auto corners = cp::convex_hull(points);
        std::rotate(corners.begin(), corners.begin()+random()%corners.size(), corners.end());
        const cp::LineHull hull(corners);
        const auto& p = hull.vertices();
        auto verify = [&](cp::Point a, cp::Point b) {
            auto side = [&](std::size_t i) { return cp::orientation(a,b,p[i%p.size()]); };
            bool positive = false, negative = false;
            int zero = 0;
            for (std::size_t i = 0; i < p.size(); ++i) {
                positive |= side(i)>0;
                negative |= side(i)<0;
                zero += !side(i);
            }
            const auto hit = hull.intersect(a,b);
            const auto expected = positive && negative ? Kind::crossing :
                zero == 0 ? Kind::disjoint : zero == 1 ? Kind::tangent : Kind::overlap;
            assert(hit.kind == expected);
            assert(hit.whole_left == !negative);
            if (hit.kind == Kind::crossing) {
                assert(side(hit.first)<0 && side(hit.first+1)>=0);
                assert(side(hit.second)>0 && side(hit.second+1)<=0);
            }
            if (hit.kind == Kind::tangent || hit.kind == Kind::overlap)
                assert(!side(hit.first) && !side(hit.second));
        };
        for (std::size_t i = 0; i < p.size(); ++i) {
            verify(p[i],p[(i+1)%p.size()]);
            verify(p[(i+1)%p.size()],p[i]);
        }
        for (int q = 0; q < 110; ++q) {
            const auto a = point(), b = point();
            if (!(a == b)) verify(a,b);
        }
    }
}

void test_circle_intersections() {
    using cp::intersect_circles;
    assert(intersect_circles({{0,0},4},{{0,0},4}).count == -1);
    assert(intersect_circles({{0,0},4},{{0,0},3}).count == 0);
    assert(intersect_circles({{0,0},0},{{0,0},0}).count == 1);
    assert(intersect_circles({{1,0},0},{{0,0},1}).count == 1);
    assert(intersect_circles({{1,0},0},{{0,0},2}).count == 0);
    assert(intersect_circles({{2,0},2},{{0,0},4}).count == 1);
    assert(intersect_circles({{6,0},2},{{0,0},4}).count == 1);

    const auto tiny = intersect_circles({{0,0},5e-120L},{{6e-120L,0},5e-120L});
    assert(tiny.count == 2 && std::abs(tiny.points[0].y/4e-120L - 1)<1e-12L);
    const auto huge = intersect_circles({{0,0},5e120L},{{6e120L,0},5e120L});
    assert(huge.count == 2 && std::abs(huge.points[0].y/4e120L - 1)<1e-12L);

    std::mt19937 random(7034);
    for (int trial = 0; trial < 6000; ++trial) {
        const int x = int(random()%33)-16, y = int(random()%33)-16;
        const int r = random()%19, s = random()%19;
        const int d2 = x*x+y*y, diff2 = (r-s)*(r-s), sum2 = (r+s)*(r+s);
        const int expected = !d2 && r == s && r ? -1 :
            d2 < diff2 || d2 > sum2 ? 0 : d2 == diff2 || d2 == sum2 ? 1 : 2;
        const cp::Circle a{{0,0},r*1.L}, b{{x*1.L,y*1.L},s*1.L};
        const auto hit = intersect_circles(a,b);
        const auto reverse = intersect_circles(b,a);
        assert(hit.count == expected && reverse.count == expected);
        for (int i = 0; i < hit.count; ++i) {
            const auto p = hit.points[i];
            assert(std::abs(std::hypot(p.x,p.y)-r) < 1e-9L);
            assert(std::abs(std::hypot(p.x-x,p.y-y)-s) < 1e-9L);
            const auto dist = [p](auto q) { return std::hypot(p.x-q.x,p.y-q.y); };
            assert(std::min(dist(reverse.points[0]),dist(reverse.points[1])) < 1e-9L);
        }
        if (expected == 2)
            assert(std::hypot(hit.points[0].x-hit.points[1].x,hit.points[0].y-hit.points[1].y) > 0);
    }
}

} // namespace

int main() {
    test_line_hull_intersections();
    test_circle_intersections();
}
