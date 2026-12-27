// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MINIMUM_ENCLOSING_CIRCLE_HPP
#define CP_PRINT_MINIMUM_ENCLOSING_CIRCLE_HPP
#include <algorithm>
#include <cmath>
#include <complex>
#include <random>
#include <utility>
#include <vector>

namespace cp {
using CircleCoord = std::complex<long double>;

inline std::pair<CircleCoord, long double> minimum_enclosing_circle(
    std::vector<CircleCoord> points, unsigned seed = 0) {
    using Z = CircleCoord;
    Z origin = points.empty() ? Z{} : points.front();
    for (auto& p : points) p -= origin;
    std::shuffle(points.begin(), points.end(), std::mt19937(seed));
    Z center{};
    long double radius2 = 0;
    auto outside = [&](Z p) { return norm(p - center) > radius2 * (1 + 1e-12L); };

    for (int i = 0; i < int(points.size()); ++i) if (outside(points[i])) {
        Z a = points[i];
        center = a;
        radius2 = 0;
        for (int j = 0; j < i; ++j) if (outside(points[j])) {
            Z b = points[j];
            center = (a + b) / 2.L;
            radius2 = norm(a - center);
            for (int k = 0; k < j; ++k) if (outside(points[k])) {
                Z c = points[k], u = b - a, v = c - a;
                auto cross = imag(conj(u) * v);
                if (cross != 0) {
                    center = a + Z(0, 1) * (u * norm(v) - v * norm(u)) / (2 * cross);
                } else {
                    auto ab = norm(a - b), ac = norm(a - c),
                         bc = norm(b - c);
                    center = (ab >= ac && ab >= bc ? a + b
                              : ac >= bc ? a + c : b + c) / 2.L;
                }
                radius2 = std::max({norm(a - center),
                                    norm(b - center), norm(c - center)});
            }
        }
    }
    return {origin + center, std::sqrt(radius2)};
}
} // namespace cp
#endif
