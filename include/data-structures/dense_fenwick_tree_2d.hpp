// SPDX-License-Identifier: MIT
#ifndef CP_DENSE_FENWICK_TREE_2D_HPP
#define CP_DENSE_FENWICK_TREE_2D_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>
#include "data-structures/fenwick_tree.hpp"

namespace cp {
// Updates are declared up front. Rows are dense indices; columns are sparse.
class DenseFenwick2D {
public:
    using Coordinate = std::int64_t;
    using Site = std::pair<std::size_t,Coordinate>;

    DenseFenwick2D(std::size_t rows, const std::vector<Site>& sites) : columns_(rows) {
        for (auto [x,y] : sites)
            for (; x < rows; x |= x+1) columns_[x].push_back(y);
        sums_.reserve(rows);
        for (auto& columns : columns_) {
            std::sort(columns.begin(),columns.end());
            columns.erase(std::unique(columns.begin(),columns.end()),columns.end());
            sums_.emplace_back(columns.size());
        }
    }

    void add(std::size_t x, Coordinate y, std::int64_t delta) {
        for (; x < columns_.size(); x |= x+1)
            sums_[x].add(rank(columns_[x],y),delta);
    }

    std::int64_t prefix_sum(std::size_t x, Coordinate y) const {
        std::int64_t sum = 0;
        for (; x; x &= x-1) sum += sums_[x-1].prefix_sum(rank(columns_[x-1],y));
        return sum;
    }

private:
    static std::size_t rank(const std::vector<Coordinate>& row, Coordinate y) {
        return std::lower_bound(row.begin(),row.end(),y)-row.begin();
    }

    std::vector<std::vector<Coordinate>> columns_;
    std::vector<FenwickTree> sums_;
};
} // namespace cp
#endif
