// SPDX-License-Identifier: MIT
#include <cassert>
#include <cmath>
#include <random>
#include <vector>

#include "geometry/convex_polygon_clipping.hpp"
#include "geometry/half_plane_intersection.hpp"
#include "geometry/polygon_union_area.hpp"

std::vector<cp::Point> rectangle(int x, int y, int w, int h) {
    return {{x,y},{x+w,y},{x+w,y+h},{x,y+h}};
}

void test_polygon_union_area() {
    using cp::polygon_union_area;
    const auto r = rectangle(0,0,4,3);
    assert(polygon_union_area({}) == 0);
    assert(polygon_union_area({r,r,rectangle(1,1,1,1)}) == 12);
    assert(polygon_union_area({r,rectangle(4,0,3,3)}) == 21);
    assert(std::abs(polygon_union_area({{{0,0},{4,0},{0,4}},{{1,1},{5,1},{1,5}}})-14) < 1e-12L);
    const std::vector<cp::Point> concave{{0,0},{3,0},{3,1},{1,1},{1,3},{0,3}};
    assert(polygon_union_area({concave,rectangle(1,1,2,2)}) == 9);
    assert(std::abs(polygon_union_area({
        rectangle(0,0,6,1),rectangle(0,5,6,1),rectangle(0,1,1,4),rectangle(5,1,1,4)
    })-20) < 1e-12L);

    std::mt19937 rng(3);
    for (int trial = 0; trial < 150; ++trial) {
        std::vector<std::vector<cp::Point>> rectangles;
        bool used[12][12]{};
        for (int i = 0; i < 8; ++i) {
            const int x = rng()%8, y = rng()%8, w = rng()%5+1, h = rng()%5+1;
            rectangles.push_back(rectangle(x,y,w,h));
            for (int u = x; u < x+w; ++u)
                for (int v = y; v < y+h; ++v) used[u][v] = true;
        }
        int area = 0;
        for (const auto& row : used)
            for (bool cell : row) area += cell;
        assert(std::abs(polygon_union_area(rectangles)-area) < 1e-12L);
    }
}

long double measure(const std::vector<cp::CirclePoint>& p) {
    long double result = 0;
    for (std::size_t i = 0; i < p.size(); ++i) {
        const auto a = p[i], b = p[(i+1)%p.size()];
        result += a.x*b.y-a.y*b.x;
    }
    return std::abs(result)/2;
}

void test_half_plane_intersection() {
    using cp::half_plane_intersection;
    using cp::HalfPlane;
    assert(measure(half_plane_intersection({},10)) == 400);
    assert(measure(half_plane_intersection({{{0,0},{0,-1}},{{4,0},{0,-2}}},10)) == 120);
    assert(half_plane_intersection({{{0,0},{0,-1}},{{-1,0},{0,1}}},10).empty());
    assert(half_plane_intersection({{{0,0},{0,-1}},{{0,0},{0,1}}},10).empty());
    assert(measure(half_plane_intersection({{{0,0},{1,0}},{{0,0},{0,-1}},
                                           {{2,0},{-1,1}}},10)) == 2);

    std::mt19937 rng(8);
    for (int trial = 0; trial < 300; ++trial) {
        std::vector<HalfPlane> planes;
        std::vector<cp::CirclePoint> expected{{-10,-10},{10,-10},{10,10},{-10,10}};
        for (int j = 0; j < 15; ++j) {
            auto coordinate = [&]() -> long double { return int(rng()%15)-7; };
            const cp::CirclePoint a{coordinate(),coordinate()};
            cp::CirclePoint d{coordinate(),coordinate()};
            if (!d.x && !d.y) continue;
            if (trial%2 == 0 && d.y*a.x-d.x*a.y < 0) d = {-d.x,-d.y};
            planes.push_back({a,d});
            expected = cp::clip_convex_polygon(expected,a,{a.x+d.x,a.y+d.y});
        }
        assert(std::abs(measure(half_plane_intersection(planes,10))-measure(expected)) < 1e-10L);
    }
}

int main() {
    test_polygon_union_area();
    test_half_plane_intersection();
}
