#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace course_ref {
struct PointLD { long double x, y; };

inline std::array<int, 3> regular_polygon_arc_steps(
    const std::array<PointLD, 3>& points) {
    const long double pi = std::acos(-1.0L);
    std::array<long double, 3> turns{};
    for (int i = 0; i < 3; ++i) {
        auto [x, y] = points[i];
        auto [ax, ay] = points[(i + 1) % 3];
        auto [bx, by] = points[(i + 2) % 3];
        ax -= x; ay -= y;
        bx -= x; by -= y;
        long double cross = std::abs(ax * by - ay * bx);
        if (cross == 0) throw std::invalid_argument("degenerate triangle");
        turns[i] = std::atan2(cross, ax * bx + ay * by) / pi;
    }

    constexpr long double fractionTolerance = 1e-6L;
    for (int n = 3; n <= 100; ++n) {
        bool fits = true;
        int sum = 0;
        std::array<int, 3> steps{};
        for (int i = 0; i < 3; ++i) {
            steps[i] = (int)std::round(n * turns[i]);
            fits &= steps[i] > 0 && std::abs(turns[i] - (long double)steps[i] / n)
                                   <= fractionTolerance;
            sum += steps[i];
        }
        if (fits && sum == n) return steps;
    }
    throw std::invalid_argument("no polygon within the angle tolerance");
}

inline long double regular_polygon_area_through_three(std::array<PointLD,3> p) {
    auto steps = regular_polygon_arc_steps(p);
    int sides = steps[0] + steps[1] + steps[2];
    auto distance = [](PointLD a, PointLD b) {
        return std::hypot(a.x - b.x, a.y - b.y);
    };
    long double angle = 2 * std::acos(-1.0L) / sides;
    std::array<long double, 3> chords = {
        distance(p[1], p[2]), distance(p[2], p[0]), distance(p[0], p[1])
    };
    int longest = std::max_element(chords.begin(), chords.end()) - chords.begin();
    int gap = std::min(steps[longest], sides - steps[longest]);
    long double radius = chords[longest] / (2 * std::sin(gap * angle / 2));
    return sides * radius * radius * std::sin(angle) / 2;
}
}  // namespace course_ref
