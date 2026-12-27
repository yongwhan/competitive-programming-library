// SPDX-License-Identifier: MIT
#ifndef CP_SEGMENT_TREE_BEATS_HPP
#define CP_SEGMENT_TREE_BEATS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {

class SegmentTreeBeats {
public:
    using Value = std::int64_t;

    explicit SegmentTreeBeats(const std::vector<Value>& values) : size_(values.size()) {
        if (size_ > nodes_.max_size() / 4) {
            throw std::length_error("segment tree beats is too large");
        }
        if (size_ != 0) {
            nodes_.resize(4 * size_);
            build(1, 0, size_, values);
        }
    }

    std::size_t size() const { return size_; }

    void range_add(std::size_t left, std::size_t right, Value value) {
        update_range(left, right, value, Operation::Add);
    }

    void range_chmin(std::size_t left, std::size_t right, Value ceiling) {
        update_range(left, right, ceiling, Operation::Chmin);
    }

    void range_chmax(std::size_t left, std::size_t right, Value floor) {
        update_range(left, right, floor, Operation::Chmax);
    }

    Value range_sum(std::size_t left, std::size_t right) {
        assert(left <= right && right <= size_);
        return left == right ? 0 : sum(1, 0, size_, left, right);
    }

private:
    static constexpr Value lowest = std::numeric_limits<Value>::lowest();
    static constexpr Value highest = std::numeric_limits<Value>::max();
    enum class Operation { Add, Chmin, Chmax };

    struct Node {
        Value sum;
        Value min;
        Value max;
        Value second_min;
        Value second_max;
        Value min_count;
        Value max_count;
        Value add = 0;
    };

    void build(std::size_t id, std::size_t begin, std::size_t end,
               const std::vector<Value>& values) {
        if (end - begin == 1) {
            const auto x = values[begin];
            nodes_[id] = {x, x, x, highest, lowest, 1, 1};
            return;
        }
        const auto middle = begin + (end - begin) / 2;
        build(2 * id, begin, middle, values);
        build(2 * id + 1, middle, end, values);
        pull(id);
    }

    void pull(std::size_t id) {
        const auto& a = nodes_[2 * id];
        const auto& b = nodes_[2 * id + 1];
        const auto min = std::min(a.min, b.min);
        const auto max = std::max(a.max, b.max);
        nodes_[id] = {
            a.sum + b.sum, min, max,
            std::min(a.min == min ? a.second_min : a.min, b.min == min ? b.second_min : b.min),
            std::max(a.max == max ? a.second_max : a.max, b.max == max ? b.second_max : b.max),
            (a.min == min ? a.min_count : 0) + (b.min == min ? b.min_count : 0),
            (a.max == max ? a.max_count : 0) + (b.max == max ? b.max_count : 0),
        };
    }

    static void assign(Node& node, Value value, Value length) {
        node = {value * length, value, value, highest, lowest, length, length};
    }

    static void add(Node& node, Value value, Value length) {
        if (node.min == node.max) {
            assign(node, node.min + value, length);
            return;
        }
        node.sum += value * length;
        node.second_min += value;
        node.second_max += value;
        node.min += value;
        node.max += value;
        node.add += value;
    }

    static void lower_max(Node& node, Value value) {
        node.sum += (value - node.max) * node.max_count;
        if (node.min == node.max) {
            node.min = value;
        } else if (node.second_min == node.max) {
            node.second_min = value;
        }
        node.max = value;
    }

    static void raise_min(Node& node, Value value) {
        node.sum += (value - node.min) * node.min_count;
        if (node.max == node.min) {
            node.max = value;
        } else if (node.second_max == node.min) {
            node.second_max = value;
        }
        node.min = value;
    }

    void push(std::size_t id, std::size_t begin, std::size_t middle, std::size_t end) {
        auto& parent = nodes_[id];
        auto& left = nodes_[2 * id];
        auto& right = nodes_[2 * id + 1];
        if (parent.min == parent.max) {
            assign(left, parent.min, static_cast<Value>(middle - begin));
            assign(right, parent.min, static_cast<Value>(end - middle));
            parent.add = 0;
            return;
        }
        if (parent.add != 0) {
            add(left, parent.add, static_cast<Value>(middle - begin));
            add(right, parent.add, static_cast<Value>(end - middle));
            parent.add = 0;
        }
        for (auto* child : {&left, &right}) {
            if (child->max > parent.max) {
                lower_max(*child, parent.max);
            }
            if (child->min < parent.min) {
                raise_min(*child, parent.min);
            }
        }
    }

    void update_range(std::size_t left, std::size_t right, Value value, Operation operation) {
        assert(left <= right && right <= size_);
        if (left != right) {
            update(1, 0, size_, left, right, value, operation);
        }
    }

    void update(std::size_t id, std::size_t begin, std::size_t end, std::size_t left,
                std::size_t right, Value value, Operation operation) {
        auto& node = nodes_[id];
        if ((operation == Operation::Chmin && node.max <= value) ||
            (operation == Operation::Chmax && node.min >= value)) {
            return;
        }
        if (left <= begin && end <= right) {
            if (operation == Operation::Add) {
                add(node, value, static_cast<Value>(end - begin));
                return;
            }
            if (operation == Operation::Chmin && (node.min == node.max || node.second_max < value)) {
                lower_max(node, value);
                return;
            }
            if (operation == Operation::Chmax && (node.min == node.max || value < node.second_min)) {
                raise_min(node, value);
                return;
            }
        }
        const auto middle = begin + (end - begin) / 2;
        push(id, begin, middle, end);
        if (left < middle) {
            update(2 * id, begin, middle, left, right, value, operation);
        }
        if (middle < right) {
            update(2 * id + 1, middle, end, left, right, value, operation);
        }
        pull(id);
    }

    Value sum(std::size_t id, std::size_t begin, std::size_t end,
              std::size_t left, std::size_t right) {
        if (left <= begin && end <= right) {
            return nodes_[id].sum;
        }
        const auto middle = begin + (end - begin) / 2;
        push(id, begin, middle, end);
        Value result = 0;
        if (left < middle) {
            result += sum(2 * id, begin, middle, left, right);
        }
        if (middle < right) {
            result += sum(2 * id + 1, middle, end, left, right);
        }
        return result;
    }

    std::size_t size_;
    std::vector<Node> nodes_;
};

}  // namespace cp
#endif
