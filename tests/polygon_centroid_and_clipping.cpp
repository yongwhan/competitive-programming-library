// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <vector>

#include "geometry/convex_polygon_clipping.hpp"
#include "geometry/polygon_centroid.hpp"

bool near_point(cp::CirclePoint a, cp::CirclePoint b) {
    return std::abs(a.x-b.x) < 1e-12L && std::abs(a.y-b.y) < 1e-12L;
}

void test_polygon_centroid() {
    using cp::polygon_centroid;
    const auto triangle = polygon_centroid({{0,0},{6,0},{0,3}});
    assert(triangle && near_point(*triangle,{2,1}));

    // Union of rectangles [0,4] x [0,1] and [0,1] x [1,3].
    std::vector<cp::CirclePoint> p{{0,0},{4,0},{4,1},{1,1},{1,3},{0,3}};
    const cp::CirclePoint expected{1.5L,1};
    const auto concave = polygon_centroid(p);
    assert(concave && near_point(*concave,expected));
    std::reverse(p.begin(),p.end());
    const auto reversed = polygon_centroid(p);
    assert(reversed && near_point(*reversed,expected));

    const auto translated = polygon_centroid({
        {1e12L,1e12L},{1e12L+8,1e12L},{1e12L+8,1e12L+6},{1e12L,1e12L+6}
    });
    assert(translated && near_point(*translated,{1e12L+4,1e12L+3}));
    assert(!polygon_centroid({}));
    assert(!polygon_centroid({{0,0},{1,1},{2,2}}));
}

void test_convex_polygon_clipping() {
    using cp::clip_convex_polygon;
    using cp::intersect_convex_polygons;
    const std::vector<cp::CirclePoint> square{{0,0},{4,0},{4,4},{0,4}};
    const auto half = clip_convex_polygon(square,{0,0},{4,4});
    assert(half.size() == 3);
    assert(near_point(half[0],{0,0}) && near_point(half[1],{4,4}) && near_point(half[2],{0,4}));

    const auto side = clip_convex_polygon(square,{0,4},{4,4});
    assert(side.size() == 2 && near_point(side[0],{4,4}) && near_point(side[1],{0,4}));
    const auto trimmed = clip_convex_polygon(side,{2,0},{2,4});
    assert(trimmed.size() == 2 && near_point(trimmed[0],{2,4}) && near_point(trimmed[1],{0,4}));
    assert(clip_convex_polygon(square,{0,5},{4,5}).empty());
    const auto touch = clip_convex_polygon(square,{0,8},{8,0});
    assert(touch.size() == 1 && near_point(touch[0],{4,4}));

    const auto clipped = intersect_convex_polygons(square,{{2,1},{5,1},{5,3},{2,3}});
    assert(clipped.size() == 4);
    const std::array<cp::CirclePoint,4> expected{{{2,1},{4,1},{4,3},{2,3}}};
    for (auto point : expected)
        assert(std::any_of(clipped.begin(),clipped.end(),[&](auto q) { return near_point(q,point); }));
    assert(intersect_convex_polygons(square,{{5,0},{6,0},{6,1},{5,1}}).empty());
    const auto shared = intersect_convex_polygons(square,{{4,0},{6,0},{6,4},{4,4}});
    assert(shared.size() == 2 && near_point(shared[0],{4,0}) && near_point(shared[1],{4,4}));
}

int main() {
    test_polygon_centroid();
    test_convex_polygon_clipping();
}
