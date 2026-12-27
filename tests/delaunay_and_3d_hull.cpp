// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cassert>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <vector>

#include "geometry/convex_hull_3d.hpp"
#include "geometry/delaunay.hpp"

namespace {

__int128_t incircle(cp::Point a, cp::Point b, cp::Point c, cp::Point d) {
    const auto lift = [d](cp::Point p) -> __int128_t {
        using Wide = __int128_t;
        return Wide(p.x-d.x)*(p.x+d.x) + Wide(p.y-d.y)*(p.y+d.y);
    };
    return lift(a)*cp::orientation(d,b,c) - lift(b)*cp::orientation(d,a,c)
         + lift(c)*cp::orientation(d,a,b);
}

void test_delaunay() {
    assert(cp::delaunay_triangulation({}).edges.empty());
    const auto flat = cp::delaunay_triangulation({{2,0},{0,0},{2,0},{1,0}});
    assert(flat.triangles.empty() && flat.edges.size() == 2);
    assert((flat.edges[0] == std::array<int,2>{1,3}));
    assert((flat.edges[1] == std::array<int,2>{3,0}));
    std::mt19937 rng(9227);
    for (int test = 0; test < 700; ++test) {
        std::vector<cp::Point> p;
        for (int i = 0, n = 2+rng()%25; i < n; ++i)
            p.push_back({int(rng()%13)-6,int(rng()%13)-6});
        const auto mesh = cp::delaunay_triangulation(p);
        std::set<std::array<int,2>> edges;
        std::set<int> present;
        for (auto e : mesh.edges) {
            assert(e[0] != e[1] && !(p[e[0]] == p[e[1]]));
            if (e[0] > e[1]) std::swap(e[0],e[1]);
            assert(edges.insert(e).second);
            for (int i : e) {
                assert(present.count(i) || std::find(p.begin(),p.end(),p[i]) == p.begin()+i);
                present.insert(i);
            }
        }
        const std::set<cp::Point> unique(p.begin(),p.end());
        assert(present.size() == (unique.size() == 1 ? 0 : unique.size()));
        assert(mesh.edges.size()+1 == unique.size()+mesh.triangles.size());
        std::int64_t triangles_area = 0;
        for (const auto& f : mesh.triangles) {
            const auto a = p[f[0]], b = p[f[1]], c = p[f[2]];
            const auto area = cp::orientation(a,b,c);
            assert(area > 0);
            triangles_area += area;
            for (int j = 0; j < 3; ++j) {
                const auto u = f[j], v = f[(j+1)%3];
                assert(edges.count({std::min(u,v),std::max(u,v)}));
            }
            for (auto d : p) assert(incircle(a,b,c,d) <= 0);
        }
        const auto hull = cp::convex_hull(p);
        std::int64_t polygon_area = 0;
        for (std::size_t i = 2; i < hull.size(); ++i)
            polygon_area += cp::orientation(hull[0],hull[i-1],hull[i]);
        assert(triangles_area == polygon_area);
    }
}

using Plane = std::array<std::int64_t,4>;

Plane plane(cp::Point3 a, cp::Point3 b, cp::Point3 c) {
    const auto n = cp::cross3(b-a,c-a);
    const auto divisor = std::gcd(std::gcd(n.x,n.y),n.z);
    if (!divisor) return {};
    return {n.x/divisor,n.y/divisor,n.z/divisor,std::int64_t(cp::dot3(n,a)/divisor)};
}

void test_3d_hull() {
    assert(cp::convex_hull_3d({}).empty());
    assert(cp::convex_hull_3d({{0,0,0},{1,0,0},{0,1,0},{1,1,0}}).empty());
    std::vector<cp::Point3> cube;
    for (int x : {-1,1}) for (int y : {-1,1}) for (int z : {-1,1})
        cube.push_back({x,y,z});
    cube.push_back({0,0,1});
    cube.push_back({0,0,0});
    const auto box = cp::convex_hull_3d(cube);
    std::set<Plane> walls;
    __int128_t volume6 = 0;
    for (auto [a,b,c] : box) {
        walls.insert(plane(cube[a],cube[b],cube[c]));
        volume6 += cp::dot3(cube[a],cp::cross3(cube[b],cube[c]));
    }
    assert(walls.size() == 6 && volume6 == 48);
    constexpr std::int64_t big = 1'000'000'000;
    const auto huge = cp::convex_hull_3d({{-big,-big,-big},{big,-big,-big},
                                          {-big,big,-big},{-big,-big,big}});
    assert(huge.size() == 4);
    std::mt19937 rng(46951);
    for (int trial = 0; trial < 450; ++trial) {
        std::vector<cp::Point3> p;
        for (int i = 0, n = 4+rng()%12; i < n; ++i)
            p.push_back({int(rng()%7)-3,int(rng()%7)-3,int(rng()%7)-3});
        std::set<Plane> expected, actual;
        for (std::size_t a = 0; a < p.size(); ++a)
            for (std::size_t b = a+1; b < p.size(); ++b)
                for (std::size_t c = b+1; c < p.size(); ++c) {
                    bool pos = false, neg = false;
                    for (auto x : p) {
                        const auto side = cp::orientation3(p[a],p[b],p[c],x);
                        pos |= side > 0;
                        neg |= side < 0;
                    }
                    if (pos != neg) expected.insert(pos ? plane(p[b],p[a],p[c]) : plane(p[a],p[b],p[c]));
                }
        const auto hull = cp::convex_hull_3d(p);
        std::map<std::pair<int,int>,int> edges;
        for (const auto& f : hull) {
            const auto pl = plane(p[f[0]],p[f[1]],p[f[2]]);
            assert(pl != Plane{});
            actual.insert(pl);
            for (auto x : p) assert(cp::orientation3(p[f[0]],p[f[1]],p[f[2]],x) <= 0);
            for (int i = 0; i < 3; ++i) ++edges[{f[i],f[(i+1)%3]}];
        }
        for (auto [pair,count] : edges) {
            const auto [a,b] = pair;
            const auto it = edges.find({b,a});
            assert(count == 1 && it != edges.end() && it->second == 1);
        }
        assert(actual == expected);
    }
}

} // namespace

int main() {
    test_delaunay();
    test_3d_hull();
}
