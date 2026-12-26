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

private:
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
