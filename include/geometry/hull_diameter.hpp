// SPDX-License-Identifier: MIT
#ifndef CP_HULL_DIAMETER_HPP
#define CP_HULL_DIAMETER_HPP
#include <cstddef>
#include <utility>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {
// Nonempty counterclockwise hull without repeated or collinear vertices.
inline std::pair<std::size_t,std::size_t> hull_diameter(const std::vector<Point>& h) {
    auto n = h.size();
    if (n < 2) return {};
    std::pair<std::size_t,std::size_t> best{};
    std::int64_t distance = 0;
    auto check = [&](auto a, auto b) {
        auto d = squared_distance(h[a],h[b]);
        if (d > distance) { distance = d; best = {a,b}; }
    };
    for (std::size_t i = 0, j = 1; i < n; ++i) {
        auto k = (i+1)%n;
        auto area = [&](auto q) { return orientation(h[i],h[k],h[q]); };
        while (area((j+1)%n) > area(j)) j = (j+1)%n;
        check(i,j);
        check(k,j);
        auto q = (j+1)%n;
        if (area(q) == area(j)) { check(i,q); check(k,q); }
    }
    return best;
}
} // namespace cp
#endif
