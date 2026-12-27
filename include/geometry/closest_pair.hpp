// SPDX-License-Identifier: MIT
#ifndef CP_CLOSEST_PAIR_HPP
#define CP_CLOSEST_PAIR_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {

struct ClosestPair {
    std::size_t first;
    std::size_t second;
    std::int64_t squared_distance;
};

// Returns original indices of any minimizing pair. Uses the cp::Point coordinate bounds.
inline std::optional<ClosestPair> closest_pair(const std::vector<Point>& points) {
    const auto size = points.size();
    if (size < 2) {
        return std::nullopt;
    }
    std::vector<std::size_t> order(size), buffer(size);
    for (std::size_t i = 0; i < size; ++i) {
        order[i] = i;
    }
    const auto by_y = [&](std::size_t a, std::size_t b) { return points[a].y < points[b].y; };
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        return points[a] < points[b];
    });
    ClosestPair best{0, 1, std::numeric_limits<std::int64_t>::max()};
    const auto consider = [&](std::size_t a, std::size_t b) {
        const auto dx = points[a].x - points[b].x;
        const auto dy = points[a].y - points[b].y;
        const auto distance = dx * dx + dy * dy;
        if (distance < best.squared_distance) {
            best = {std::min(a, b), std::max(a, b), distance};
        }
    };
    const auto divide = [&](const auto& self, std::size_t begin, std::size_t end) -> void {
        if (end - begin <= 3) {
            for (auto i = begin; i < end; ++i) {
                for (auto j = begin; j < i; ++j) {
                    consider(order[i], order[j]);
                }
            }
            std::sort(order.begin() + begin, order.begin() + end, by_y);
            return;
        }
        const auto mid = begin + (end - begin) / 2;
        const auto split_x = points[order[mid]].x;
        self(self, begin, mid);
        self(self, mid, end);
        std::merge(order.begin() + begin, order.begin() + mid,
                   order.begin() + mid, order.begin() + end, buffer.begin() + begin, by_y);
        std::copy(buffer.begin() + begin, buffer.begin() + end, order.begin() + begin);

        auto strip_end = begin;
        for (auto i = begin; i < end; ++i) {
            const auto point = order[i];
            const auto dx = points[point].x - split_x;
            if (dx * dx >= best.squared_distance) {
                continue;
            }
            for (auto j = strip_end; j > begin; --j) {
                const auto previous = buffer[j - 1];
                const auto dy = points[point].y - points[previous].y;
                if (dy * dy >= best.squared_distance) {
                    break;
                }
                consider(point, previous);
            }
            buffer[strip_end++] = point;
        }
    };
    divide(divide, 0, size);
    return best;
}

}  // namespace cp
#endif
