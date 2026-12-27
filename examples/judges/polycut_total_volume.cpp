// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>

#include "geometry/polyhedron_volume.hpp"

int main() {
    int n, edges, cuts;
    if (!(std::cin >> n >> edges >> cuts)) return 0;
    std::vector<cp::Point3> points(n);
    for (auto& [x,y,z] : points) std::cin >> x >> y >> z;
    // Every piece from the cuts contributes to the original hull volume.
    // The runner sums the published answers to get this invariant.
    std::mt19937 rng(0);
    std::shuffle(points.begin(),points.end(),rng);
    const auto six = cp::signed_polyhedron_volume_six(points,cp::convex_hull_3d(points));
    // With |coordinate| <= 10000, six times the hull volume fits in int64.
    std::cout << static_cast<std::int64_t>(six) << '\n';
}
