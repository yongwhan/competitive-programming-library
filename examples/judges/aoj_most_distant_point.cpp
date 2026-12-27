// SPDX-License-Identifier: MIT
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

#include "geometry/half_plane_intersection.hpp"

int main() {
    int n;
    while (std::cin >> n && n) {
        std::vector<cp::CirclePoint> p(n), normal(n);
        std::vector<cp::HalfPlane> edges(n);
        for (auto& q : p) std::cin >> q.x >> q.y;
        for (int i = 0; i < n; ++i) {
            const auto a = p[i], b = p[(i+1)%n];
            const auto dx = b.x-a.x, dy = b.y-a.y;
            const auto length = std::hypot(dx,dy);
            edges[i] = {a,{dx,dy}};
            normal[i] = {-dy/length,dx/length};
        }
        long double lo = 0, hi = 10000;
        for (int step = 0; step < 55; ++step) {
            const auto mid = (lo+hi)/2;
            auto shifted = edges;
            for (int i = 0; i < n; ++i) {
                shifted[i].p.x += mid*normal[i].x;
                shifted[i].p.y += mid*normal[i].y;
            }
            if (cp::half_plane_intersection(shifted,20000).empty()) hi = mid;
            else lo = mid;
        }
        std::cout << std::fixed << std::setprecision(7) << (lo+hi)/2 << '\n';
    }
}
