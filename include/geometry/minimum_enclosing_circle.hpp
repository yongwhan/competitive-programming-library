// SPDX-License-Identifier: MIT
#ifndef CP_MINIMUM_ENCLOSING_CIRCLE_HPP
#define CP_MINIMUM_ENCLOSING_CIRCLE_HPP
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {
struct EnclosingCircle {
    Point a{}, b{}, c{};
    int support = 0;

    // -1 inside, 0 on the boundary, +1 outside. Integer predicates are exact.
    int side(Point p) const {
        using Wide = __int128_t;
        if (support <= 1) return support && p == a ? 0 : 1;
        Wide value;
        if (support == 2) {
            value = Wide(p.x-a.x)*(p.x-b.x) + Wide(p.y-a.y)*(p.y-b.y);
        } else {
            auto norm = [p](Point q) -> Wide {
                const auto x = q.x-p.x, y = q.y-p.y;
                return Wide(x)*x + Wide(y)*y;
            };
            // Three support points are stored counterclockwise.
            value = norm(b)*orientation(p,a,c) - norm(a)*orientation(p,b,c)
                  - norm(c)*orientation(p,a,b);
        }
        return (value > 0) - (value < 0);
    }

    // Approximate geometry. An empty input returns center (0,0), radius zero.
    std::pair<long double, long double> center() const {
        if (support <= 1) return {a.x, a.y};
        if (support == 2) return {(a.x+b.x)/2.L, (a.y+b.y)/2.L};
        using Wide = __int128_t;
        const Wide x = b.x-a.x, y = b.y-a.y, u = c.x-a.x, v = c.y-a.y;
        const auto m = x*x+y*y, n = u*u+v*v;
        const auto d = 2.L*orientation(a,b,c);
        return {a.x + (m*v-n*y)/d, a.y + (x*n-u*m)/d};
    }
    long double radius() const {
        const auto [x, y] = center();
        return std::hypot(x-a.x, y-a.y);
    }
};

// Expected O(n) for a random permutation. Use a fresh seed for adversarial inputs.
inline EnclosingCircle minimum_enclosing_circle(std::vector<Point> p, std::uint64_t seed = 0) {
    std::mt19937_64 random(seed);
    std::shuffle(p.begin(), p.end(), random);
    auto through = [](Point a, Point b, Point c) -> EnclosingCircle {
        const auto turn = orientation(a,b,c);
        if (!turn) {
            if (b < a) std::swap(a,b);
            if (c < a) a = c;
            if (b < c) b = c;
            return {a,b,{},2};
        }
        if (turn < 0) std::swap(b,c);
        return {a,b,c,3};
    };
    EnclosingCircle circle;
    for (std::size_t i = 0; i < p.size(); ++i) if (circle.side(p[i]) > 0) {
        circle = {p[i],{},{},1};
        for (std::size_t j = 0; j < i; ++j) if (circle.side(p[j]) > 0) {
            circle = {p[i],p[j],{},2};
            for (std::size_t k = 0; k < j; ++k)
                if (circle.side(p[k]) > 0) circle = through(p[i],p[j],p[k]);
        }
    }
    return circle;
}
} // namespace cp
#endif
