// SPDX-License-Identifier: MIT
#ifndef CP_LAZY_SEGMENT_TREE_HPP
#define CP_LAZY_SEGMENT_TREE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// Combine is associative with a two-sided identity. Map must distribute over
// combine, using the segment length. Compose(newer, older) applies older first.
template <class Value, class Action, class Combine, class Map, class Compose>
class LazySegmentTree {
public:
    LazySegmentTree(const std::vector<Value>& values, Value identity, Combine combine, Map map, Compose compose)
        : count_(values.size()), identity_(std::move(identity)), combine_(std::move(combine)),
          map_(std::move(map)), compose_(std::move(compose)), nodes_(storage_size(count_), identity_),
          pending_(nodes_.size()) {
        if (count_ != 0) {
            build(1, 0, count_, values);
        }
    }

    void set(std::size_t index, const Value& value) {
        assert(index < count_);
        set(1, 0, count_, index, value);
    }

    void apply(std::size_t begin, std::size_t end, const Action& action) {
        assert(begin <= end && end <= count_);
        if (begin != end) {
            apply(1, 0, count_, begin, end, action);
        }
    }

    // Fold [begin, end) in the original order. Reading may propagate pending actions.
    Value fold(std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= count_);
        return begin == end ? identity_ : fold(1, 0, count_, begin, end);
    }

    Value all_fold() const { return count_ == 0 ? identity_ : nodes_[1]; }

    // Find the longest valid fold starting at begin or ending at end.
    // The predicate accepts identity and stays false once the fold is extended past its boundary.
    template <class Predicate>
    std::size_t max_right(std::size_t begin, Predicate predicate) {
        assert(begin <= count_ && predicate(identity_));
        if (begin == count_) {
            return count_;
        }
        Value aggregate = identity_;
        return scan_right(1, 0, count_, begin, aggregate, predicate);
    }

    template <class Predicate>
    std::size_t min_left(std::size_t end, Predicate predicate) {
        assert(end <= count_ && predicate(identity_));
        if (end == 0) {
            return 0;
        }
        Value aggregate = identity_;
        return scan_left(1, 0, count_, end, aggregate, predicate);
    }

private:
    template <class Predicate>
    std::size_t scan_right(std::size_t node, std::size_t left, std::size_t right,
                           std::size_t begin, Value& aggregate, Predicate& predicate) {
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
        push(node, middle - left, right - middle);
        const auto first = scan_right(2 * node, left, middle, begin, aggregate, predicate);
        return first != count_ ? first : scan_right(2 * node + 1, middle, right, begin, aggregate, predicate);
    }

    template <class Predicate>
    std::size_t scan_left(std::size_t node, std::size_t left, std::size_t right,
                          std::size_t end, Value& aggregate, Predicate& predicate) {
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
        push(node, middle - left, right - middle);
        const auto first = scan_left(2 * node + 1, middle, right, end, aggregate, predicate);
        return first != 0 ? first : scan_left(2 * node, left, middle, end, aggregate, predicate);
    }

    static std::size_t storage_size(std::size_t count) {
        const auto limit = std::min(std::vector<Value>{}.max_size(),
                                    std::vector<std::optional<Action>>{}.max_size());
        if (count > limit / 4) {
            throw std::length_error("lazy segment tree is too large");
        }
        return 4 * count;
    }

    void build(std::size_t node, std::size_t left, std::size_t right, const std::vector<Value>& values) {
        if (right - left == 1) {
            nodes_[node] = values[left];
            return;
        }
        const auto middle = left + (right - left) / 2;
        build(2 * node, left, middle, values);
        build(2 * node + 1, middle, right, values);
        pull(node);
    }

    void pull(std::size_t node) {
        nodes_[node] = combine_(nodes_[2 * node], nodes_[2 * node + 1]);
    }

    void apply_to(std::size_t node, std::size_t length, const Action& action) {
        nodes_[node] = map_(action, nodes_[node], length);
        if (length > 1) {
            if (pending_[node]) {
                pending_[node] = compose_(action, *pending_[node]);
            } else {
                pending_[node] = action;
            }
        }
    }

    void push(std::size_t node, std::size_t left_length, std::size_t right_length) {
        if (pending_[node]) {
            apply_to(2 * node, left_length, *pending_[node]);
            apply_to(2 * node + 1, right_length, *pending_[node]);
            pending_[node].reset();
        }
    }

    void set(std::size_t node, std::size_t left, std::size_t right,
             std::size_t index, const Value& value) {
        if (right - left == 1) {
            nodes_[node] = value;
            return;
        }
        const auto middle = left + (right - left) / 2;
        push(node, middle - left, right - middle);
        if (index < middle) {
            set(2 * node, left, middle, index, value);
        } else {
            set(2 * node + 1, middle, right, index, value);
        }
        pull(node);
    }

    void apply(std::size_t node, std::size_t left, std::size_t right,
               std::size_t begin, std::size_t end, const Action& action) {
        if (end <= left || right <= begin) {
            return;
        }
        if (begin <= left && right <= end) {
            apply_to(node, right - left, action);
            return;
        }
        const auto middle = left + (right - left) / 2;
        push(node, middle - left, right - middle);
        apply(2 * node, left, middle, begin, end, action);
        apply(2 * node + 1, middle, right, begin, end, action);
        pull(node);
    }

    Value fold(std::size_t node, std::size_t left, std::size_t right,
               std::size_t begin, std::size_t end) {
        if (end <= left || right <= begin) {
            return identity_;
        }
        if (begin <= left && right <= end) {
            return nodes_[node];
        }
        const auto middle = left + (right - left) / 2;
        push(node, middle - left, right - middle);
        const auto first = fold(2 * node, left, middle, begin, end);
        const auto second = fold(2 * node + 1, middle, right, begin, end);
        return combine_(first, second);
    }

    std::size_t count_;
    Value identity_;
    Combine combine_;
    Map map_;
    Compose compose_;
    std::vector<Value> nodes_;
    std::vector<std::optional<Action>> pending_;
};

}  // namespace cp
#endif
