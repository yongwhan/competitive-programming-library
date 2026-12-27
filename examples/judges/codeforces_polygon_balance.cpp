// SPDX-License-Identifier: MIT
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

#include "geometry/polygon_centroid.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, queries;
    if (!(std::cin >> n >> queries)) return 0;
    std::vector<cp::CirclePoint> p(n);
    for (auto& q : p) std::cin >> q.x >> q.y;
    const auto center = cp::polygon_centroid(p);
    if (!center) return 1;

    int fixed[2] = {0,1};
    auto local = p.front(), world = local;
    long double c = 1, s = 0;
    auto position = [&](cp::CirclePoint q) {
        const auto x = q.x-local.x, y = q.y-local.y;
        return cp::CirclePoint{world.x+c*x-s*y,world.y+s*x+c*y};
    };

    std::cout << std::fixed << std::setprecision(10);
    while (queries--) {
        int type, vertex;
        std::cin >> type >> vertex;
        --vertex;
        if (type == 2) {
            const auto q = position(p[vertex]);
            std::cout << q.x << ' ' << q.y << '\n';
            continue;
        }
        int next;
        std::cin >> next;
        const int removed = fixed[0] == vertex ? 0 : 1;
        const auto pivot = p[fixed[1-removed]];
        world = position(pivot);
        local = pivot;
        const auto dx = center->x-pivot.x, dy = center->y-pivot.y;
        const auto length = std::hypot(dx,dy);
        c = -dy/length;
        s = -dx/length;
        fixed[removed] = next-1;
    }
}
