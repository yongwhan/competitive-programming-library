// SPDX-License-Identifier: MIT
#include <cmath>
#include <iostream>

#include "geometry/spherical_distance.hpp"

int main() {
    const long double radians = std::acos(-1.0L) / 180;
    long double a, b, c, d;
    while (std::cin >> a >> b >> c >> d && !(a == -1 && b == -1 && c == -1 && d == -1)) {
        const auto km = cp::spherical_distance(a*radians,b*radians,c*radians,d*radians,6378.1L);
        std::cout << std::llround(km) << '\n';
    }
}
