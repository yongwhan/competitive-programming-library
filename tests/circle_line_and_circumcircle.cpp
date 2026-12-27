// SPDX-License-Identifier: MIT
#include <cassert>
#include <cmath>

#include "geometry/circumcircle.hpp"
#include "geometry/line_circle_intersection.hpp"

void test_line_circle_intersection() {
    using cp::intersect_line_circle;
    const cp::Circle circle{{7,-4},5};
    const auto secant = intersect_line_circle(circle,{0,-1},{1,-1});
    assert(secant.count == 2);
    assert(std::abs(secant.points[0].x-3) < 1e-12L && secant.points[0].y == -1);
    assert(std::abs(secant.points[1].x-11) < 1e-12L && secant.points[1].y == -1);
    const auto reversed = intersect_line_circle(circle,{1,-1},{0,-1});
    assert(reversed.count == 2 && std::abs(reversed.points[0].x-11) < 1e-12L);

    const auto tangent = intersect_line_circle(circle,{4,0},{8,3});
    assert(tangent.count == 1);
    assert(std::abs(tangent.points[0].x-4) < 1e-12L);
    assert(std::abs(tangent.points[0].y) < 1e-12L);

    assert(intersect_line_circle(circle,{0,2},{1,2}).count == 0);
    assert(intersect_line_circle(circle,{0,1},{0,1}).count == 0);
    assert(intersect_line_circle({{2,2},0},{0,0},{3,3}).count == 1);
    assert(intersect_line_circle({{2,2},0},{0,1},{3,4}).count == 0);
    assert(intersect_line_circle(circle,{0,1+1e-13L},{1,1+1e-13L}).count == 1);
    assert(intersect_line_circle(circle,{0,1+1e-13L},{1,1+1e-13L},0).count == 0);

    const auto close = intersect_line_circle(circle,{0,1-1e-8L},{1,1-1e-8L});
    assert(close.count == 2);
    for (const auto p : close.points)
        assert(std::abs(std::hypot(p.x-7,p.y+4)-5) < 1e-12L);
}

void test_circumcircle() {
    using cp::circumcircle;
    const auto right = circumcircle({123,456},{127,456},{123,459});
    assert(right && right->center.x == 125 && right->center.y == 457.5L);
    assert(right->radius == 2.5L);
    const auto reversed = circumcircle({123,456},{123,459},{127,456});
    assert(reversed && reversed->center.x == 125 && reversed->center.y == 457.5L);
    assert(!circumcircle({1,1},{2,2},{3,3}));
    assert(!circumcircle({1,1},{1,1},{3,3}));

    const auto thin = circumcircle({0,0},{1,0},{2,1e-8L});
    assert(thin && std::abs(thin->center.x-0.5L) < 1e-12L);
    assert(std::abs(thin->center.y/1e8L-1) < 1e-12L);
    assert(std::abs(thin->radius/1e8L-1) < 1e-12L);
}

int main() {
    test_line_circle_intersection();
    test_circumcircle();
}
