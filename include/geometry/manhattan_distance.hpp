// SPDX-License-Identifier: MIT
#ifndef CP_MANHATTAN_DISTANCE_HPP
#define CP_MANHATTAN_DISTANCE_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "geometry/integer_point.hpp"

namespace cp {

// Maintains the diameter of an insertion-only set of points.
class ManhattanBounds {
public:
    void add(Point point) {
        const auto sum = point.x + point.y;
        const auto difference = point.x - point.y;
        if (empty_) {
            min_sum_ = max_sum_ = sum;
            min_difference_ = max_difference_ = difference;
            empty_ = false;
        } else {
            min_sum_ = std::min(min_sum_, sum);
            max_sum_ = std::max(max_sum_, sum);
            min_difference_ = std::min(min_difference_, difference);
            max_difference_ = std::max(max_difference_, difference);
        }
    }

    std::int64_t diameter() const {
        return std::max(max_sum_ - min_sum_, max_difference_ - min_difference_);
    }

private:
    bool empty_ = true;
    std::int64_t min_sum_ = 0, max_sum_ = 0, min_difference_ = 0, max_difference_ = 0;
};

// Exact decimal total over unordered pairs, for up to 200,000 cp::Point values.
inline std::string sum_manhattan_distances(const std::vector<Point>& points) {
    constexpr std::uint64_t base = 1'000'000'000'000'000'000;
    std::uint64_t high = 0, low = 0;
    std::vector<std::int64_t> coordinates(points.size());
    const auto accumulate_axis = [&] {
        std::sort(coordinates.begin(), coordinates.end());
        std::int64_t prefix = 0;
        for (std::size_t i = 0; i < coordinates.size(); ++i) {
            const auto value = coordinates[i];
            low += static_cast<std::uint64_t>(value * static_cast<std::int64_t>(i) - prefix);
            if (low >= base) {
                low -= base;
                ++high;
            }
            prefix += value;
        }
    };
    for (std::size_t i = 0; i < points.size(); ++i) coordinates[i] = points[i].x;
    accumulate_axis();
    for (std::size_t i = 0; i < points.size(); ++i) coordinates[i] = points[i].y;
    accumulate_axis();

    const auto digits = std::to_string(low);
    return high == 0 ? digits : std::to_string(high) + std::string(18 - digits.size(), '0') + digits;
}

}  // namespace cp

#endif
