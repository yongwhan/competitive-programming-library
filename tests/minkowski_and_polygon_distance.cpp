// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <utility>
#include <vector>

#include "geometry/convex_polygon_distance.hpp"
#include "geometry/minkowski_sum.hpp"
#include "geometry/polygon.hpp"

void test_minkowski_sum() {
    using cp::Point;
    using cp::minkowski_sum;
    assert(minkowski_sum({},{{1,2}}).empty());
    assert((minkowski_sum({{3,4}},{{1,-1}}) == std::vector<Point>{{4,3}}));
    assert((minkowski_sum({{3,0},{0,0}},{{-2,0},{0,0}}) == std::vector<Point>{{-2,0},{3,0}}));
    assert((minkowski_sum({{0,0},{2,0}},{{0,0},{0,3}}) ==
            std::vector<Point>{{0,0},{2,0},{2,3},{0,3}}));
    constexpr long long m = 1000000000000LL;
    assert((minkowski_sum({{0,0},{m,1}},{{0,0},{1,m}}) ==
            std::vector<Point>{{0,0},{m,1},{m+1,m+1},{1,m}}));

    std::mt19937 rng(9);
    for (int trial = 0; trial < 300; ++trial) {
        auto random_hull = [&]() {
            std::vector<Point> points;
            for (int i = 0, n = rng()%12+1; i < n; ++i)
                points.push_back({int(rng()%9)-4,int(rng()%9)-4});
            auto h = cp::convex_hull(std::move(points));
            std::rotate(h.begin(),h.begin()+rng()%h.size(),h.end());
            return h;
        };
        const auto a = random_hull(), b = random_hull();
        std::vector<Point> products;
        for (auto p : a)
            for (auto q : b) products.push_back({p.x+q.x,p.y+q.y});
        auto expected = cp::convex_hull(std::move(products));
        auto actual = minkowski_sum(a,b);
        std::rotate(actual.begin(),std::min_element(actual.begin(),actual.end()),actual.end());
        assert(actual == expected);
    }
}

long double point_segment_distance(cp::Point a, cp::Point b, cp::Point p) {
    const long double dx = b.x-a.x, dy = b.y-a.y;
    const long double x = p.x-a.x, y = p.y-a.y;
    const auto norm = dx*dx+dy*dy;
    const auto t = norm ? std::clamp((x*dx+y*dy)/norm,0.L,1.L) : 0.L;
    return std::hypot(x-t*dx,y-t*dy);
}

long double brute_polygon_distance(const std::vector<cp::Point>& a, const std::vector<cp::Point>& b) {
    using cp::PointLocation;
    if ((a.size() >= 3 && cp::point_in_polygon(a,b.front()) != PointLocation::outside) ||
        (b.size() >= 3 && cp::point_in_polygon(b,a.front()) != PointLocation::outside)) return 0;
    auto best = std::numeric_limits<long double>::infinity();
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto p = a[i], q = a[(i+1)%a.size()];
        for (std::size_t j = 0; j < b.size(); ++j) {
            const auto u = b[j], v = b[(j+1)%b.size()];
            if (cp::segments_intersect(p,q,u,v)) return 0;
            best = std::min({best,point_segment_distance(p,q,u),point_segment_distance(p,q,v),
                             point_segment_distance(u,v,p),point_segment_distance(u,v,q)});
        }
    }
    return best;
}

void test_convex_polygon_distance() {
    using cp::Point;
    using cp::convex_polygon_distance;
    const std::vector<Point> square{{0,0},{2,0},{2,2},{0,2}};
    assert(std::isinf(convex_polygon_distance(square,{})));
    assert(convex_polygon_distance(square,{{1,1}}) == 0);
    assert(convex_polygon_distance(square,{{1,1},{4,1},{1,4}}) == 0);
    assert(convex_polygon_distance(square,{{2,1},{4,1},{4,3},{2,3}}) == 0);
    assert(convex_polygon_distance({{0,0},{4,4}},{{2,2},{6,6}}) == 0);
    assert(convex_polygon_distance({{0,0}},{{3,4}}) == 5);
    assert(convex_polygon_distance({{0,0},{1,0},{1,1},{0,1}},
                                   {{2,0},{3,0},{3,1},{2,1}}) == 1);

    std::mt19937 rng(19);
    for (int trial = 0; trial < 300; ++trial) {
        std::vector<Point> a, b;
        for (int i = 0, n = rng()%12+1; i < n; ++i)
            a.push_back({int(rng()%21)-10,int(rng()%21)-10});
        const int shift = rng()%50;
        for (int i = 0, n = rng()%12+1; i < n; ++i)
            b.push_back({int(rng()%21)-10+shift,int(rng()%21)-10});
        a = cp::convex_hull(std::move(a));
        b = cp::convex_hull(std::move(b));
        const auto d = convex_polygon_distance(a,b);
        assert(std::abs(d-brute_polygon_distance(a,b)) < 1e-12L);
        assert(std::abs(d-convex_polygon_distance(b,a)) < 1e-12L);
    }
}

int main() {
    test_minkowski_sum();
    test_convex_polygon_distance();
}
