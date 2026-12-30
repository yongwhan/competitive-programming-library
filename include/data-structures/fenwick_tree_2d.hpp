// SPDX-License-Identifier: MIT
#ifndef CP_FENWICK_TREE_2D_HPP
#define CP_FENWICK_TREE_2D_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "data-structures/dense_fenwick_tree_2d.hpp"

namespace cp {

// A sparse 2D Fenwick tree. Declare all update locations before the first update.
class FenwickTree2D {
public:
    using Coordinate = std::int64_t;
    using Point = std::pair<Coordinate, Coordinate>;

    explicit FenwickTree2D(std::vector<Point> locations) : locations_(std::move(locations)), sums_(0,{}) {
        std::sort(locations_.begin(), locations_.end());
        locations_.erase(std::unique(locations_.begin(), locations_.end()), locations_.end());
        for (const auto& point : locations_) {
            if (xs_.empty() || xs_.back() != point.first) {
                xs_.push_back(point.first);
            }
        }

        std::vector<DenseFenwick2D::Site> sites;
        sites.reserve(locations_.size());
        for (auto [x,y] : locations_) sites.emplace_back(lower(xs_,x),y);
        sums_ = DenseFenwick2D(xs_.size(),sites);
    }

    // Returns false and leaves the sums unchanged if the point was not declared.
    bool add(Coordinate x, Coordinate y, std::int64_t delta) {
        if (!std::binary_search(locations_.begin(), locations_.end(), Point{x, y})) {
            return false;
        }
        sums_.add(lower(xs_,x),y,delta);
        return true;
    }

    // Sum over x < x_end and y < y_end.
    std::int64_t prefix_sum(Coordinate x_end, Coordinate y_end) const {
        return sums_.prefix_sum(lower(xs_,x_end),y_end);
    }

    // Sum over [x_begin, x_end) × [y_begin, y_end).
    std::int64_t rectangle_sum(Coordinate x_begin, Coordinate y_begin,
                               Coordinate x_end, Coordinate y_end) const {
        assert(x_begin <= x_end && y_begin <= y_end);
        if (x_begin == x_end || y_begin == y_end) {
            return 0;
        }
        return (prefix_sum(x_end, y_end) - prefix_sum(x_begin, y_end)) -
               (prefix_sum(x_end, y_begin) - prefix_sum(x_begin, y_begin));
    }

private:
    static std::size_t lower(const std::vector<Coordinate>& coordinates, Coordinate value) {
        return static_cast<std::size_t>(
            std::lower_bound(coordinates.begin(), coordinates.end(), value) - coordinates.begin());
    }

    std::vector<Point> locations_;
    std::vector<Coordinate> xs_;
    DenseFenwick2D sums_;
};

}  // namespace cp
#endif
