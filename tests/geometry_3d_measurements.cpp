// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cmath>

#include "geometry/polyhedron_volume.hpp"
#include "geometry/spherical_distance.hpp"

void test_polyhedron_volume() {
    using cp::Point3;
    using Face = std::array<int,3>;
    using Wide = __int128_t;
    using cp::signed_polyhedron_volume_six;

    assert(signed_polyhedron_volume_six({}, {}) == 0);
    const std::vector<Point3> tetrahedron{{20,30,40},{21,30,40},{20,31,40},{20,30,41}};
    auto faces = cp::convex_hull_3d(tetrahedron);
    assert(signed_polyhedron_volume_six(tetrahedron,faces) == 1);
    for (auto& f : faces) std::swap(f[0],f[1]);
    assert(signed_polyhedron_volume_six(tetrahedron,faces) == -1);

    // An outward L-shaped prism, with area 3 and height 4.
    std::vector<Point3> prism{{0,0,0},{2,0,0},{2,1,0},{1,1,0},{1,2,0},{0,2,0}};
    for (int i = 0; i < 6; ++i) prism.push_back({prism[i].x,prism[i].y,4});
    faces.clear();
    for (auto [a,b,c] : {Face{0,1,2},Face{0,2,3},Face{0,3,4},Face{0,4,5}}) {
        faces.push_back({c,b,a});
        faces.push_back({a+6,b+6,c+6});
    }
    for (int i = 0; i < 6; ++i) {
        const int j = (i+1)%6;
        faces.push_back({i,j,j+6});
        faces.push_back({i,j+6,i+6});
    }
    assert(signed_polyhedron_volume_six(prism,faces) == 6*3*4);

    const auto limit = 1000000000LL;
    std::vector<Point3> cube;
    for (auto x : {-limit,limit})
        for (auto y : {-limit,limit})
            for (auto z : {-limit,limit}) cube.push_back({x,y,z});
    assert(signed_polyhedron_volume_six(cube,cp::convex_hull_3d(cube)) ==
           Wide(6) * (2*limit) * (2*limit) * (2*limit));
}

void test_spherical_distance() {
    using cp::spherical_distance;
    const auto pi = std::acos(-1.0L);
    assert(spherical_distance(0.25L,1,0.25L,1,7) == 0);
    assert(spherical_distance(0,0,0,pi,0) == 0);
    assert(std::abs(spherical_distance(0,0,pi/2,0,2) - pi) < 1e-15L);
    assert(std::abs(spherical_distance(pi/2,0,pi/2,pi,1)) < 1e-15L);
    const auto tiny = 1e-12L;
    assert(std::abs(spherical_distance(0,0,tiny,0,1) - tiny) < 1e-24L);
    assert(std::abs(spherical_distance(0,0,0,pi-tiny,1) - (pi-tiny)) < 1e-15L);
    assert(std::abs(spherical_distance(0,pi-tiny,0,-pi+tiny,1) - 2*tiny) < 1e-15L);
    const auto d = spherical_distance(0.25L,-1,-0.75L,2,5);
    assert(std::abs(d - spherical_distance(-0.75L,2,0.25L,-1,5)) < 1e-14L);
}

int main() {
    test_polyhedron_volume();
    test_spherical_distance();
}
