// SPDX-License-Identifier: MIT
#ifndef CP_ORDER_UPDATE_METRICS_HPP
#define CP_ORDER_UPDATE_METRICS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <limits>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

namespace cp {

class RankedStackWeights {
    using Extrema = std::pair<int, int>;
    struct Combine {
        Extrema operator()(const Extrema& a, const Extrema& b) const {
            return {std::min(a.first, b.first), std::max(a.second, b.second)};
        }
    };
    struct Map {
        Extrema operator()(int delta, const Extrema& values, std::size_t) const {
            return {values.first + delta, values.second + delta};
        }
    };
    struct Compose {
        int operator()(int newer, int older) const { return newer + older; }
    };

public:
    explicit RankedStackWeights(std::size_t ranks)
        : balance_(std::vector<Extrema>(ranks), {std::numeric_limits<int>::max(),
                                                std::numeric_limits<int>::min()}, {}, {}, {}) {}

    // rank is zero-based in increasing order of positive coin weights.
    char add(std::size_t rank, bool left) {
        balance_.apply(0, rank + 1, left ? 1 : -1);
        const auto [minimum, maximum] = balance_.all_fold();
        if (minimum >= 0 && maximum > 0) return '>';
        if (maximum <= 0 && minimum < 0) return '<';
        return '?';
    }

private:
    LazySegmentTree<Extrema, int, Combine, Map, Compose> balance_;
};

class BinaryRunTracker {
public:
    explicit BinaryRunTracker(std::string_view bits) : size_(bits.size()) {
        assert(size_ != 0);
        boundary_.insert(0);
        boundary_.insert(size_);
        lengths_.insert(size_);
        for (std::size_t i = 1; i < bits.size(); ++i) {
            if (bits[i] != bits[i - 1]) toggle(i);
        }
    }

    std::size_t flip(std::size_t index) {
        assert(index < size_);
        if (index > 0) toggle(index);
        if (index + 1 < size_) toggle(index + 1);
        return longest();
    }

    std::size_t longest() const { return *lengths_.rbegin(); }

private:
    void toggle(std::size_t index) {
        const auto before = boundary_.lower_bound(index);
        const auto left = *std::prev(before);
        if (*before == index) {
            const auto right = *std::next(before);
            lengths_.erase(lengths_.find(index - left));
            lengths_.erase(lengths_.find(right - index));
            lengths_.insert(right - left);
            boundary_.erase(before);
        } else {
            const auto right = *before;
            lengths_.erase(lengths_.find(right - left));
            lengths_.insert(index - left);
            lengths_.insert(right - index);
            boundary_.insert(before, index);
        }
    }

    std::size_t size_;
    std::set<std::size_t> boundary_;
    std::multiset<std::size_t> lengths_;
};

}  // namespace cp
#endif
