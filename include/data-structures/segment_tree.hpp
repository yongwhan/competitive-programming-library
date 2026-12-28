// SPDX-License-Identifier: MIT

#ifndef CP_SEGMENT_TREE_HPP
#define CP_SEGMENT_TREE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

#include "data-structures/point_range_fold.hpp"

namespace cp {

// Combine must be associative, and identity must be neutral on both sides.
template <class Value, class Combine>
class SegmentTree : private PointRangeFold<Value, Combine> {
    using Core = PointRangeFold<Value, Combine>;
    using Core::base;
    using Core::op;
    using Core::tree;
    using Core::unit;

    static std::size_t padded(std::size_t n) {
        std::size_t capacity = 1;
        while (capacity < n) {
            capacity *= 2;
        }
        return capacity;
    }

public:
    SegmentTree(const std::vector<Value>& values, Value identity, Combine op)
        : Core(padded(values.size()), identity, op), count_(values.size()) {
        std::copy(values.begin(), values.end(), tree.begin() + base);
        for (auto i = base; --i;) {
            this->pull(i);
        }
    }

    void set(std::size_t index, const Value& value) {
        assert(index < count_);
        Core::set(index, value);
    }

    // Fold the half-open range [begin, end) in its original order.
    Value fold(std::size_t begin, std::size_t end) const {
        assert(begin <= end && end <= count_);
        return Core::fold(begin, end);
    }

    Value all_fold() const { return tree[1]; }

    // Find the longest valid fold starting at begin or ending at end.
    // The predicate accepts identity and stays false once the fold is extended past its boundary.
    template <class Predicate>
    std::size_t max_right(std::size_t begin, Predicate predicate) const {
        assert(begin <= count_ && predicate(unit));
        if (begin == count_) {
            return count_;
        }
        Value aggregate = unit;
        return scan_right(1, 0, base, begin, aggregate, predicate);
    }

    template <class Predicate>
    std::size_t min_left(std::size_t end, Predicate predicate) const {
        assert(end <= count_ && predicate(unit));
        if (end == 0) {
            return 0;
        }
        Value aggregate = unit;
        return scan_left(1, 0, base, end, aggregate, predicate);
    }

private:
    template <class Predicate>
    std::size_t scan_right(std::size_t node, std::size_t left, std::size_t right,
                           std::size_t begin, Value& aggregate, Predicate& predicate) const {
        if (right <= begin) {
            return count_;
        }
        if (begin <= left) {
            const Value candidate = op(aggregate, tree[node]);
            if (predicate(candidate)) {
                aggregate = candidate;
                return count_;
            }
            if (right - left == 1) {
                return left;
            }
        }
        const auto middle = left + (right - left) / 2;
        const auto first = scan_right(2 * node, left, middle, begin, aggregate, predicate);
        return first != count_ ? first : scan_right(2 * node + 1, middle, right, begin, aggregate, predicate);
    }

    template <class Predicate>
    std::size_t scan_left(std::size_t node, std::size_t left, std::size_t right,
                          std::size_t end, Value& aggregate, Predicate& predicate) const {
        if (end <= left) {
            return 0;
        }
        if (right <= end) {
            const Value candidate = op(tree[node], aggregate);
            if (predicate(candidate)) {
                aggregate = candidate;
                return 0;
            }
            if (right - left == 1) {
                return right;
            }
        }
        const auto middle = left + (right - left) / 2;
        const auto first = scan_left(2 * node + 1, middle, right, end, aggregate, predicate);
        return first != 0 ? first : scan_left(2 * node, left, middle, end, aggregate, predicate);
    }

    std::size_t count_;
};

}  // namespace cp

#endif
