// SPDX-License-Identifier: MIT
#ifndef CP_POLYHEDRON_VOLUME_HPP
#define CP_POLYHEDRON_VOLUME_HPP
#include "geometry/convex_hull_3d.hpp"

namespace cp {
inline __int128_t signed_polyhedron_volume_six(
    const std::vector<Point3>& p, const std::vector<std::array<int,3>>& faces) {
    if (faces.empty()) return 0;
    const auto origin = p[faces.front()[0]];
    __int128_t volume = 0;
    for (auto [a,b,c] : faces) volume += orientation3(origin,p[a],p[b],p[c]);
    return volume;
}
} // namespace cp
#endif
