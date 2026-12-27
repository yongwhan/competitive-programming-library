// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

#include "geometry/convex_polygon_queries.hpp"
#include "geometry/minimum_enclosing_circle.hpp"

namespace {

void test_convex_queries() {
    using Location = cp::PointLocation;
    assert(cp::point_in_convex_polygon({}, {0, 0}) == Location::outside);
    assert(cp::point_in_convex_polygon({{3, 2}}, {3, 2}) == Location::boundary);
    assert(cp::point_in_convex_polygon({{3, 2}, {-3, 2}}, {0, 2}) == Location::boundary);
    assert(cp::point_in_convex_polygon({{3, 2}, {-3, 2}}, {-4, 2}) == Location::outside);
    const std::int64_t b = 1'000'000'000;
    const std::vector<cp::Point> square{{-b, -b}, {b, -b}, {b, b}, {-b, b}};
    assert(cp::point_in_convex_polygon(square, {0, 0}) == Location::inside);
    assert(cp::point_in_convex_polygon(square, {b, b}) == Location::boundary);
    assert(cp::point_in_convex_polygon({{0, 0}, {4, 0}, {0, 4}}, {5, 0}) == Location::outside);

    std::mt19937 random(69167);
    for (int trial = 0; trial < 700; ++trial) {
        std::vector<cp::Point> points;
        for (int i = 0, n = random()%40; i < n; ++i)
            points.push_back({int(random()%17)-8, int(random()%17)-8});
        auto hull = cp::convex_hull(points);
        if (!hull.empty()) std::rotate(hull.begin(), hull.begin() + random()%hull.size(), hull.end());
        if (trial % 2) std::reverse(hull.begin(), hull.end());
        for (int x = -9; x <= 9; ++x)
            for (int y = -9; y <= 9; ++y)
                assert(cp::point_in_convex_polygon(hull, {x, y}) == cp::point_in_polygon(hull, {x, y}));
    }

    // A strict chain of 50,001 parabolic points, with a closing upper edge.
    std::vector<cp::Point> hull;
    for (int x = -25000; x <= 25000; ++x) hull.push_back({x, x*x});
    for (int x = -24999; x < 25000; ++x) {
        assert(cp::point_in_convex_polygon(hull, {x, x*x}) == Location::boundary);
        assert(cp::point_in_convex_polygon(hull, {x, x*x+1}) == Location::inside);
        assert(cp::point_in_convex_polygon(hull, {x, x*x-1}) == Location::outside);
    }
}

void test_enclosing_circle() {
    const auto empty = cp::minimum_enclosing_circle({});
    assert(empty.support == 0 && empty.side({0, 0}) > 0 && empty.radius() == 0);
    const auto singleton = cp::minimum_enclosing_circle({{23, -29}, {23, -29}});
    assert(singleton.support == 1 && singleton.side({23, -29}) == 0);
    assert(singleton.radius() == 0 && singleton.side({23, -28}) > 0);
    const auto collinear = cp::minimum_enclosing_circle({{-18, -9}, {-4, -2}, {18, 9}, {0, 0}});
    assert(collinear.support == 2 && collinear.side({0, 0}) < 0);
    assert(collinear.side({-18, -9}) == 0 && collinear.side({18, 9}) == 0);
    const std::int64_t b = 1'000'000'000;
    const auto wide = cp::minimum_enclosing_circle({{-b,0},{b,0},{0,b},{0,-b},{b-1,1}});
    assert(wide.side({0, -b}) == 0 && wide.side({b-1, 1}) < 0);
    assert(wide.side({b, 1}) > 0);
    const auto acute = cp::minimum_enclosing_circle({{0,0},{6,0},{2,4}});
    assert(acute.support == 3 && acute.side({3, 1}) < 0 && acute.side({3, 5}) > 0);
    const auto scaled = cp::minimum_enclosing_circle({{-b,-b},{b,0},{0,b}});
    assert(scaled.support == 3 && scaled.side({-b,0}) < 0 && scaled.side({-b,b}) > 0);
}

void test_circle_against_oracle() {
    std::mt19937 random(13966);
    for (int trial = 0; trial < 1600; ++trial) {
        std::vector<cp::Point> p;
        for (int i = 0, n = 1 + random()%10; i < n; ++i)
            p.push_back({int(random()%15)-7, int(random()%15)-7});
        long double best = std::numeric_limits<long double>::infinity();
        auto offer = [&](long double x, long double y, cp::Point support) {
            auto square = [=](cp::Point q) {
                return (q.x-x)*(q.x-x) + (q.y-y)*(q.y-y);
            };
            const auto radius = square(support);
            for (auto q : p) if (square(q) > radius + 1e-9L) return;
            best = std::min(best, radius);
        };
        for (auto a : p) {
            offer(a.x, a.y, a);
            for (auto b : p) {
                offer((a.x+b.x)/2.L, (a.y+b.y)/2.L, a);
                for (auto c : p) {
                    const auto d = 2.L * cp::orientation(a,b,c);
                    if (!d) continue;
                    const auto a2 = a.x*a.x + a.y*a.y;
                    const auto b2 = b.x*b.x + b.y*b.y;
                    const auto c2 = c.x*c.x + c.y*c.y;
                    offer((a2*(b.y-c.y)+b2*(c.y-a.y)+c2*(a.y-b.y))/d,
                          (a2*(c.x-b.x)+b2*(a.x-c.x)+c2*(b.x-a.x))/d, a);
                }
            }
        }
        const auto circle = cp::minimum_enclosing_circle(p, random());
        assert(std::abs(circle.radius()*circle.radius()-best) < 1e-8L);
        for (auto q : p) {
            const auto [x,y] = circle.center();
            const auto distance2 = (q.x-x)*(q.x-x) + (q.y-y)*(q.y-y);
            assert(circle.side(q) <= 0);
            assert((circle.side(q) == 0) == (std::abs(distance2-best) < 1e-8L));
        }
    }
}

} // namespace

int main() {
    test_convex_queries();
    test_enclosing_circle();
    test_circle_against_oracle();
}
