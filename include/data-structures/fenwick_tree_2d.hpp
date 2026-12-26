// SPDX-License-Identifier: MIT
#ifndef CP_FENWICK_TREE_2D_HPP
#define CP_FENWICK_TREE_2D_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace cp {

// A sparse 2D Fenwick tree. Declare all update locations before the first update.
class FenwickTree2D {
public:
    using Coordinate = std::int64_t;
    using Point = std::pair<Coordinate, Coordinate>;

    explicit FenwickTree2D(std::vector<Point> locations) : locations_(std::move(locations)) {
        std::sort(locations_.begin(), locations_.end());
        locations_.erase(std::unique(locations_.begin(), locations_.end()), locations_.end());
        for (const auto& point : locations_) {
            if (xs_.empty() || xs_.back() != point.first) {
                xs_.push_back(point.first);
            }
        }

        ys_.resize(xs_.size());
        for (const auto& [x, y] : locations_) {
            for (auto i = lower(xs_, x) + 1; i <= xs_.size(); i += low_bit(i)) {
                ys_[i - 1].push_back(y);
            }
        }
        sums_.reserve(xs_.size());
        for (auto& coordinates : ys_) {
            std::sort(coordinates.begin(), coordinates.end());
            coordinates.erase(std::unique(coordinates.begin(), coordinates.end()), coordinates.end());
            sums_.emplace_back(coordinates.size());
        }
    }

    // Returns false and leaves the sums unchanged if the point was not declared.
    bool add(Coordinate x, Coordinate y, std::int64_t delta) {
        if (!std::binary_search(locations_.begin(), locations_.end(), Point{x, y})) {
            return false;
        }
        for (auto i = lower(xs_, x) + 1; i <= xs_.size(); i += low_bit(i)) {
            sums_[i - 1].add(lower(ys_[i - 1], y), delta);
        }
        return true;
    }

    // Sum over x < x_end and y < y_end.
    std::int64_t prefix_sum(Coordinate x_end, Coordinate y_end) const {
        std::int64_t total = 0;
        for (auto i = lower(xs_, x_end); i != 0; i -= low_bit(i)) {
            total += sums_[i - 1].prefix_sum(lower(ys_[i - 1], y_end));
        }
        return total;
    }

    // Sum over [x_begin, x_end) × [y_begin, y_end).
    std::int64_t rectangle_sum(Coordinate x_begin, Coordinate y_begin,
                               Coordinate x_end, Coordinate y_end) const {
        assert(x_begin <= x_end && y_begin <= y_end);
        return (prefix_sum(x_end, y_end) - prefix_sum(x_begin, y_end)) -
               (prefix_sum(x_end, y_begin) - prefix_sum(x_begin, y_begin));
    }

private:
    static std::size_t low_bit(std::size_t i) { return i & (std::size_t{0} - i); }

    static std::size_t lower(const std::vector<Coordinate>& coordinates, Coordinate value) {
        return static_cast<std::size_t>(
            std::lower_bound(coordinates.begin(), coordinates.end(), value) - coordinates.begin());
    }

    std::vector<Point> locations_;
    std::vector<Coordinate> xs_;
    std::vector<std::vector<Coordinate>> ys_;
    std::vector<FenwickTree> sums_;
};

}  // namespace cp
#endif
