// SPDX-License-Identifier: MIT
#ifndef CP_IMPLICIT_TREAP_HPP
#define CP_IMPLICIT_TREAP_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

namespace cp {

// A position-indexed sequence. Combine is associative and identity is neutral.
template <class Value, class Combine>
class ImplicitTreap {
public:
    ImplicitTreap(const std::vector<Value>& values, const Value& identity, Combine combine,
                  std::uint64_t seed = 0x91d45e3bULL)
        : combine_(std::move(combine)), random_(seed) {
        nodes_.reserve(values.size() + 1);
        nodes_.emplace_back(identity, 0);
        nodes_[0].size = 0;

        // The spine contains the unfinished right edge of the Cartesian tree.
        std::vector<std::size_t> spine;
        for (const auto& value : values) {
            const auto node = allocate(value);
            std::size_t subtree = 0;
            while (!spine.empty() && nodes_[spine.back()].priority <= nodes_[node].priority) {
                subtree = spine.back();
                pull(subtree);
                spine.pop_back();
            }
            nodes_[node].left = subtree;
            if (!spine.empty()) {
                nodes_[spine.back()].right = node;
            }
            spine.push_back(node);
        }
        for (auto it = spine.rbegin(); it != spine.rend(); ++it) {
            pull(*it);
        }
        if (!spine.empty()) {
            root_ = spine.front();
        }
    }

    std::size_t size() const { return nodes_[root_].size; }

    void insert(std::size_t position, const Value& value) {
        assert(position <= size());
        const auto node = allocate(value);
        const auto [left, right] = split(root_, position);
        root_ = merge(merge(left, node), right);
    }

    void erase(std::size_t position) {
        assert(position < size());
        const auto [left, rest] = split(root_, position);
        const auto [removed, right] = split(rest, 1);
        root_ = merge(left, right);
        free_.push_back(removed);
    }

    void reverse(std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= size());
        if (end - begin <= 1) {
            return;
        }
        const auto [left, rest] = split(root_, begin);
        const auto [middle, right] = split(rest, end - begin);
        reverse_node(middle);
        root_ = merge(merge(left, middle), right);
    }

    // Fold [begin, end) in sequence order, returning identity for an empty range.
    Value fold(std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= size());
        return begin == end ? nodes_[0].forward : fold(root_, begin, end);
    }

private:
    struct Node {
        Node(const Value& value, std::uint64_t priority)
            : value(value), forward(value), backward(value), priority(priority) {}

        Value value, forward, backward;
        std::uint64_t priority;
        std::size_t left = 0, right = 0, size = 1;
        bool reversed = false;
    };

    std::size_t allocate(const Value& value) {
        if (free_.empty()) {
            nodes_.emplace_back(value, random_());
            return nodes_.size() - 1;
        }
        const auto node = free_.back();
        nodes_[node] = Node(value, random_());
        free_.pop_back();
        return node;
    }

    void pull(std::size_t node) {
        auto& entry = nodes_[node];
        const auto& left = nodes_[entry.left];
        const auto& right = nodes_[entry.right];
        entry.size = 1 + left.size + right.size;
        entry.forward = combine_(combine_(left.forward, entry.value), right.forward);
        entry.backward = combine_(combine_(right.backward, entry.value), left.backward);
    }

    void reverse_node(std::size_t node) {
        if (node != 0) {
            auto& entry = nodes_[node];
            std::swap(entry.left, entry.right);
            std::swap(entry.forward, entry.backward);
            entry.reversed = !entry.reversed;
        }
    }

    void push(std::size_t node) {
        auto& entry = nodes_[node];
        if (entry.reversed) {
            reverse_node(entry.left);
            reverse_node(entry.right);
            entry.reversed = false;
        }
    }

    std::pair<std::size_t, std::size_t> split(std::size_t node, std::size_t count) {
        if (node == 0) {
            return {0, 0};
        }
        auto& entry = nodes_[node];
        if (count == 0) {
            return {0, node};
        }
        if (count == entry.size) {
            return {node, 0};
        }
        push(node);
        const auto left_size = nodes_[entry.left].size;
        if (count <= left_size) {
            const auto [left, middle] = split(entry.left, count);
            entry.left = middle;
            pull(node);
            return {left, node};
        }
        const auto [middle, right] = split(entry.right, count - left_size - 1);
        entry.right = middle;
        pull(node);
        return {node, right};
    }

    std::size_t merge(std::size_t left, std::size_t right) {
        if (left == 0 || right == 0) {
            return left == 0 ? right : left;
        }
        if (nodes_[left].priority > nodes_[right].priority) {
            push(left);
            nodes_[left].right = merge(nodes_[left].right, right);
            pull(left);
            return left;
        }
        push(right);
        nodes_[right].left = merge(left, nodes_[right].left);
        pull(right);
        return right;
    }

    Value fold(std::size_t node, std::size_t begin, std::size_t end) {
        auto& entry = nodes_[node];
        if (begin == 0 && end == entry.size) {
            return entry.forward;
        }
        push(node);
        const auto left_size = nodes_[entry.left].size;
        Value result = nodes_[0].forward;
        if (begin < left_size) {
            result = fold(entry.left, begin, std::min(end, left_size));
        }
        if (begin <= left_size && end > left_size) {
            result = combine_(result, entry.value);
        }
        if (end > left_size + 1) {
            const auto offset = left_size + 1;
            result = combine_(result, fold(entry.right, std::max(begin, offset) - offset, end - offset));
        }
        return result;
    }

    std::vector<Node> nodes_;
    std::vector<std::size_t> free_;
    std::size_t root_ = 0;
    Combine combine_;
    std::mt19937_64 random_;
};

}  // namespace cp
#endif
