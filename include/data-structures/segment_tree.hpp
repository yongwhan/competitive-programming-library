// SPDX-License-Identifier: MIT

#ifndef CP_SEGMENT_TREE_HPP
#define CP_SEGMENT_TREE_HPP

#include <cassert>
#include <cstddef>
#include <vector>

namespace cp {

// Combine must be associative, and identity must be neutral on both sides.
template <class Value, class Combine>
class SegmentTree {
public:
    SegmentTree(const std::vector<Value>& values, Value identity, Combine combine)
        : count_(values.size()), identity_(identity), combine_(combine) {
        while (base_ < count_) {
            base_ *= 2;
        }
        nodes_.assign(2 * base_, identity_);
        for (std::size_t i = 0; i < count_; ++i) {
            nodes_[base_ + i] = values[i];
        }
        for (std::size_t i = base_ - 1; i > 0; --i) {
            update_parent(i);
        }
    }

    void set(std::size_t index, const Value& value) {
        assert(index < count_);
        index += base_;
        nodes_[index] = value;
        for (index /= 2; index > 0; index /= 2) {
            update_parent(index);
        }
    }

    // Fold the half-open range [begin, end) in its original order.
    Value fold(std::size_t begin, std::size_t end) const {
        assert(begin <= end && end <= count_);
        Value left = identity_;
        Value right = identity_;
        for (begin += base_, end += base_; begin < end; begin /= 2, end /= 2) {
            if (begin % 2 != 0) {
                left = combine_(left, nodes_[begin++]);
            }
            if (end % 2 != 0) {
                right = combine_(nodes_[--end], right);
            }
        }
        return combine_(left, right);
    }

    Value all_fold() const { return nodes_[1]; }

    // Find the longest valid fold starting at begin or ending at end.
    // The predicate accepts identity and stays false once the fold is extended past its boundary.
    template <class Predicate>
    std::size_t max_right(std::size_t begin, Predicate predicate) const {
        assert(begin <= count_ && predicate(identity_));
        if (begin == count_) {
            return count_;
        }
        Value aggregate = identity_;
        return scan_right(1, 0, base_, begin, aggregate, predicate);
    }

    template <class Predicate>
    std::size_t min_left(std::size_t end, Predicate predicate) const {
        assert(end <= count_ && predicate(identity_));
        if (end == 0) {
            return 0;
        }
        Value aggregate = identity_;
        return scan_left(1, 0, base_, end, aggregate, predicate);
    }

private:
    template <class Predicate>
    std::size_t scan_right(std::size_t node, std::size_t left, std::size_t right,
                           std::size_t begin, Value& aggregate, Predicate& predicate) const {
        if (right <= begin) {
            return count_;
        }
        if (begin <= left) {
            const Value candidate = combine_(aggregate, nodes_[node]);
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
            const Value candidate = combine_(nodes_[node], aggregate);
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

    void update_parent(std::size_t index) {
        nodes_[index] = combine_(nodes_[2 * index], nodes_[2 * index + 1]);
    }

    std::size_t count_;
    std::size_t base_ = 1;
    Value identity_;
    Combine combine_;
    std::vector<Value> nodes_;
};

}  // namespace cp

#endif
