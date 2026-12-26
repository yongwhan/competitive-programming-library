// SPDX-License-Identifier: MIT
#ifndef CP_IMPLICIT_TREAP_HPP
#define CP_IMPLICIT_TREAP_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// A position-indexed sequence. Combine is associative and identity is neutral.
template <class Value, class Combine>
class ImplicitTreap {
public:
    ImplicitTreap(const std::vector<Value>& values, const Value& identity, Combine combine,
                  std::uint64_t seed = 0x91d45e3bULL)
        : arena_(std::make_shared<Arena>(identity, std::move(combine), seed)) {
        arena_->nodes_.reserve(values.size() + 1);
        root_ = arena_->build(values);
    }

    ImplicitTreap(const ImplicitTreap& other)
        : arena_(std::make_shared<Arena>(other.arena_->nodes_[0].forward, other.arena_->combine_, 0)) {
        arena_->random_ = other.arena_->random_;
        arena_->nodes_.reserve(other.size() + 1);
        root_ = arena_->clone(*other.arena_, other.root_);
    }

    ImplicitTreap& operator=(const ImplicitTreap& other) {
        if (this != &other) {
            auto copy = other;
            *this = std::move(copy);
        }
        return *this;
    }

    ImplicitTreap(ImplicitTreap&& other) noexcept
        : arena_(other.arena_), root_(std::exchange(other.root_, 0)) {}

    ImplicitTreap& operator=(ImplicitTreap&& other) noexcept {
        if (this != &other) {
            if (arena_.use_count() > 1) {
                arena_->recycle(root_);
            }
            arena_ = other.arena_;
            root_ = std::exchange(other.root_, 0);
        }
        return *this;
    }

    ~ImplicitTreap() {
        if (arena_.use_count() > 1) {
            arena_->recycle(root_);
        }
    }

    std::size_t size() const { return arena_->nodes_[root_].size; }

    // Keep the first count values and return the remaining sequence.
    ImplicitTreap split(std::size_t count) {
        assert(count <= size());
        const auto [left, right] = arena_->split(root_, count);
        root_ = left;
        return ImplicitTreap(arena_, right);
    }

    // Append the suffix and leave it empty. Separate arenas are rebuilt with this
    // sequence's combine operation and random priorities.
    void merge(ImplicitTreap&& suffix) {
        if (this == &suffix) {
            throw std::invalid_argument("cannot merge a treap with itself");
        }
        if (suffix.root_ == 0) {
            return;
        }
        if (arena_ == suffix.arena_) {
            root_ = arena_->merge(root_, suffix.root_);
        } else {
            const auto imported = arena_->build(suffix.to_vector());
            root_ = arena_->merge(root_, imported);
            suffix.arena_->recycle(suffix.root_);
        }
        suffix.root_ = 0;
    }

    void insert(std::size_t position, const Value& value) {
        assert(position <= size());
        const auto node = arena_->allocate(value);
        const auto [left, right] = arena_->split(root_, position);
        root_ = arena_->merge(arena_->merge(left, node), right);
    }

    void erase(std::size_t position) {
        assert(position < size());
        const auto [left, rest] = arena_->split(root_, position);
        const auto [removed, right] = arena_->split(rest, 1);
        root_ = arena_->merge(left, right);
        arena_->recycle(removed);
    }

    void reverse(std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= size());
        if (end - begin <= 1) {
            return;
        }
        const auto [left, rest] = arena_->split(root_, begin);
        const auto [middle, right] = arena_->split(rest, end - begin);
        arena_->reverse_node(middle);
        root_ = arena_->merge(arena_->merge(left, middle), right);
    }

    // Fold [begin, end) in sequence order, returning identity for an empty range.
    Value fold(std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= size());
        return begin == end ? arena_->nodes_[0].forward : arena_->fold(root_, begin, end);
    }

    std::vector<Value> to_vector() {
        std::vector<Value> values;
        values.reserve(size());
        arena_->collect(root_, values);
        return values;
    }

private:
    struct Arena {
        struct Node {
            Node(const Value& value, std::uint64_t priority)
                : value(value), forward(value), backward(value), priority(priority) {}

            Value value, forward, backward;
            std::uint64_t priority;
            std::size_t left = 0, right = 0, size = 1;
            bool reversed = false;
        };

        Arena(const Value& identity, Combine combine, std::uint64_t seed)
            : combine_(std::move(combine)), random_(seed) {
            nodes_.emplace_back(identity, 0);
            nodes_[0].size = 0;
        }

        std::size_t build(const std::vector<Value>& values) {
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
            return spine.empty() ? 0 : spine.front();
        }

        std::size_t allocate(const Value& value) {
            if (free_ == 0) {
                nodes_.emplace_back(value, random_());
                return nodes_.size() - 1;
            }
            const auto node = free_;
            const auto next = nodes_[node].left;
            nodes_[node] = Node(value, random_());
            free_ = next;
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

        void collect(std::size_t node, std::vector<Value>& values) {
            if (node != 0) {
                push(node);
                collect(nodes_[node].left, values);
                values.push_back(nodes_[node].value);
                collect(nodes_[node].right, values);
            }
        }

        std::size_t clone(const Arena& source, std::size_t node) {
            if (node == 0) {
                return 0;
            }
            nodes_.push_back(source.nodes_[node]);
            const auto copy = nodes_.size() - 1;
            const auto left = clone(source, source.nodes_[node].left);
            const auto right = clone(source, source.nodes_[node].right);
            nodes_[copy].left = left;
            nodes_[copy].right = right;
            return copy;
        }

        void recycle(std::size_t node) noexcept {
            if (node != 0) {
                recycle(nodes_[node].left);
                recycle(nodes_[node].right);
                nodes_[node].left = free_;
                free_ = node;
            }
        }

        std::vector<Node> nodes_;
        std::size_t free_ = 0;
        Combine combine_;
        std::mt19937_64 random_;
    };

    ImplicitTreap(const std::shared_ptr<Arena>& arena, std::size_t root) : arena_(arena), root_(root) {}

    std::shared_ptr<Arena> arena_;
    std::size_t root_ = 0;
};

}  // namespace cp
#endif
