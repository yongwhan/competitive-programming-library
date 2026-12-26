// SPDX-License-Identifier: MIT
#ifndef CP_RANGE_ADD_SUM_HPP
#define CP_RANGE_ADD_SUM_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {

// All segment sums, lazy deltas and delta-times-length products must fit in int64_t.
class RangeAddSum {
public:
    explicit RangeAddSum(const std::vector<std::int64_t>& values)
        : size_(values.size()), tree_(node_count(size_)) {
        if (size_ > 0) {
            build(1, 0, size_, values);
        }
    }

    void add(std::size_t begin, std::size_t end, std::int64_t delta) {
        assert(begin <= end && end <= size_);
        if (begin != end) {
            add(1, 0, size_, begin, end, delta);
        }
    }

    std::int64_t sum(std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= size_);
        return begin == end ? 0 : sum(1, 0, size_, begin, end);
    }

private:
    struct Node {
        std::int64_t sum = 0;
        std::int64_t pending = 0;
    };

    static std::size_t node_count(std::size_t size) {
        if (size > std::vector<Node>().max_size() / 4 ||
            size > static_cast<std::uintmax_t>(std::numeric_limits<std::int64_t>::max())) {
            throw std::length_error("range-add tree is too large");
        }
        return 4 * size;
    }

    void build(std::size_t node, std::size_t left, std::size_t right,
               const std::vector<std::int64_t>& values) {
        if (right - left == 1) {
            tree_[node].sum = values[left];
            return;
        }
        const auto middle = left + (right - left) / 2;
        build(node * 2, left, middle, values);
        build(node * 2 + 1, middle, right, values);
        pull(node);
    }

    void pull(std::size_t node) { tree_[node].sum = tree_[node * 2].sum + tree_[node * 2 + 1].sum; }

    void apply(std::size_t node, std::size_t length, std::int64_t delta) {
        tree_[node].sum += delta * static_cast<std::int64_t>(length);
        if (length > 1) {
            tree_[node].pending += delta;
        }
    }

    void push(std::size_t node, std::size_t left_length, std::size_t right_length) {
        const auto delta = tree_[node].pending;
        apply(node * 2, left_length, delta);
        apply(node * 2 + 1, right_length, delta);
        tree_[node].pending = 0;
    }

    void add(std::size_t node, std::size_t left, std::size_t right,
             std::size_t begin, std::size_t end, std::int64_t delta) {
        if (end <= left || right <= begin) {
            return;
        }
        if (begin <= left && right <= end) {
            apply(node, right - left, delta);
            return;
        }
        const auto middle = left + (right - left) / 2;
        push(node, middle - left, right - middle);
        add(node * 2, left, middle, begin, end, delta);
        add(node * 2 + 1, middle, right, begin, end, delta);
        pull(node);
    }

    std::int64_t sum(std::size_t node, std::size_t left, std::size_t right,
                     std::size_t begin, std::size_t end) {
        if (end <= left || right <= begin) {
            return 0;
        }
        if (begin <= left && right <= end) {
            return tree_[node].sum;
        }
        const auto middle = left + (right - left) / 2;
        push(node, middle - left, right - middle);
        return sum(node * 2, left, middle, begin, end) +
               sum(node * 2 + 1, middle, right, begin, end);
    }

    std::size_t size_;
    std::vector<Node> tree_;
};

}  // namespace cp
#endif
