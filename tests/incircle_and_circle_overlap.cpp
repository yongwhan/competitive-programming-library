// SPDX-License-Identifier: MIT
#include <cassert>
#include <cmath>

#include "geometry/circle_overlap_area.hpp"
#include "geometry/triangle_incircle.hpp"

void test_triangle_incircle() {
    using cp::triangle_incircle;
    const auto result = triangle_incircle({100,200},{104,200},{100,203});
    assert(result && result->radius == 1);
    assert(std::abs(result->center.x-101) < 1e-12L);
    assert(std::abs(result->center.y-201) < 1e-12L);
    const auto reversed = triangle_incircle({100,200},{100,203},{104,200});
    assert(reversed && reversed->radius == 1);
    assert(std::abs(reversed->center.x-101) < 1e-12L);
    assert(std::abs(reversed->center.y-201) < 1e-12L);
    assert(!triangle_incircle({0,0},{1,1},{3,3}));
    assert(!triangle_incircle({0,0},{0,0},{1,1}));
    const auto thin = triangle_incircle({0,0},{2,0},{1,1e-8L});
    assert(thin && std::abs(thin->radius-5e-9L) < 1e-22L);
}

void test_circle_overlap_area() {
    using cp::circle_overlap_area;
    const auto pi = std::acos(-1.L);
    const cp::Circle unit{{0,0},1};
    assert(circle_overlap_area(unit,{{3,0},1}) == 0);
    assert(circle_overlap_area(unit,{{2,0},1}) == 0);
    assert(circle_overlap_area(unit,{{1,0},0}) == 0);
    assert(circle_overlap_area(unit,unit) == pi);
    assert(circle_overlap_area(unit,{{0,0},4}) == pi);
    assert(circle_overlap_area(unit,{{1,0},2}) == pi);

    const cp::Circle shifted{{std::sqrt(2.L),0},1};
    const auto lens = circle_overlap_area(unit,shifted);
    assert(std::abs(lens-(pi/2-1)) < 1e-14L);
    assert(circle_overlap_area(shifted,unit) == lens);
    const auto large_lens = circle_overlap_area({{0,0},3},{{3*shifted.center.x,0},3});
    assert(std::abs(large_lens-9*lens) < 1e-13L);

    const auto d = 2-1e-9L;
    const auto expected = (4.L/3)*std::pow(2-d,1.5L);
    const auto small_lens = circle_overlap_area(unit,{{d,0},1});
    assert(std::abs(small_lens/expected-1) < 1e-8L);
    const auto uneven = circle_overlap_area(unit,{{1e12L,0},1e12L});
    assert(std::abs(uneven-pi/2) < 1e-12L);
    const auto almost_contained = circle_overlap_area(unit,{{1+1e-5L,0},2});
    assert(almost_contained > pi-1e-6L && almost_contained < pi);
}

int main() {
    test_triangle_incircle();
    test_circle_overlap_area();
}
