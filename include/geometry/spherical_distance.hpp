// SPDX-License-Identifier: MIT
#ifndef CP_SPHERICAL_DISTANCE_HPP
#define CP_SPHERICAL_DISTANCE_HPP
#include <cmath>

namespace cp {
inline long double spherical_distance(long double lat1, long double lon1,
                                      long double lat2, long double lon2,
                                      long double radius) {
    const auto delta = lon2 - lon1;
    const auto half_sin = std::sin(delta / 2);
    const auto s1 = std::sin(lat1), c1 = std::cos(lat1);
    const auto s2 = std::sin(lat2), c2 = std::cos(lat2);
    const auto x = c2 * std::sin(delta);
    const auto y = std::sin(lat2 - lat1) + 2 * s1 * c2 * half_sin * half_sin;
    const auto z = s1 * s2 + c1 * c2 * std::cos(delta);
    return radius * std::atan2(std::hypot(x,y),z);
}
} // namespace cp
#endif
