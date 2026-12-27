// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "geometry/delaunay.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::Point> p(n);
    std::map<cp::Point,int> first;
    for (int i = 0; i < n; ++i) {
        std::cin >> p[i].x >> p[i].y;
        const auto [it,inserted] = first.emplace(p[i],i);
        if (!inserted) std::cout << it->second << ' ' << i << '\n';
    }
    auto edges = cp::delaunay_triangulation(p).edges;
    auto distance = [&](const auto& e) {
        const auto a = p[e[0]], b = p[e[1]];
        const auto x = a.x-b.x, y = a.y-b.y;
        return x*x+y*y;
    };
    std::sort(edges.begin(),edges.end(),[&](auto a, auto b) {
        const auto da = distance(a), db = distance(b);
        return da == db ? a < b : da < db;
    });
    cp::DisjointSet sets(n);
    for (auto [u,v] : edges)
        if (sets.unite(u,v)) std::cout << u << ' ' << v << '\n';
}
