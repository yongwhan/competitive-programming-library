// SPDX-License-Identifier: MIT
#ifndef CP_IMPLICIT_TREAP_HPP
#define CP_IMPLICIT_TREAP_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <random>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

#include "data-structures/lazy_action.hpp"

namespace cp {

// A position-indexed sequence. Combine is associative and identity is neutral.
template <class Value, class Combine, class Update = detail::NoLazyAction>
class ImplicitTreap {
    struct Arena;

public:
    using Action = typename Update::Action;

    class NodeHandle {
    public:
        NodeHandle() = default;

    private:
        friend class ImplicitTreap;

        NodeHandle(const std::shared_ptr<Arena>& arena, std::size_t index, std::uint64_t generation)
            : arena_(arena), index_(index), generation_(generation) {}

        std::weak_ptr<Arena> arena_;
        std::size_t index_ = 0;
        std::uint64_t generation_ = 0;
    };

    template <class U = Update, std::enable_if_t<!U::enabled, int> = 0>
    ImplicitTreap(const std::vector<Value>& values, const Value& identity, Combine combine,
                  std::uint64_t seed = 0x91d45e3bULL)
        : ImplicitTreap(values, identity, std::move(combine), seed, Update{}) {}

    template <class U = Update, std::enable_if_t<U::enabled, int> = 0>
    ImplicitTreap(const std::vector<Value>& values, const Value& identity, Combine combine,
                  Update update, std::uint64_t seed = 0x91d45e3bULL)
        : ImplicitTreap(values, identity, std::move(combine), seed, std::move(update)) {}

    ImplicitTreap(const ImplicitTreap& other)
        : arena_(std::make_shared<Arena>(other.arena_->nodes_[0].forward, other.arena_->combine_,
                                         other.arena_->update_, 0)) {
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

    NodeHandle node_at(std::size_t position) {
        assert(position < size());
        const auto node = arena_->node_at(root_, position);
        return NodeHandle(arena_, node, arena_->nodes_[node].generation);
    }

    // Returns an empty optional for a stale handle or a node in another sequence.
    std::optional<std::size_t> position(const NodeHandle& handle) {
        if (handle.arena_.lock() != arena_) {
            return std::nullopt;
        }
        const auto& node = arena_->nodes_[handle.index_];
        if (node.size == 0 || node.generation != handle.generation_) {
            return std::nullopt;
        }
        return arena_->position(root_, handle.index_);
    }

    // Keep the longest prefix whose ordered fold satisfies a monotone predicate.
    // The predicate must accept the identity and remain false after its first failure.
    template <class Predicate>
    ImplicitTreap split_by(Predicate&& predicate) {
        assert(predicate(arena_->nodes_[0].forward));
        return split(arena_->prefix_length(root_, predicate));
    }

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

    template <class U = Update, std::enable_if_t<U::enabled, int> = 0>
    void apply(std::size_t begin, std::size_t end, const Action& action) {
        assert(begin <= end && end <= size());
        if (begin == end) {
            return;
        }
        const auto [left, rest] = arena_->split(root_, begin);
        const auto [middle, right] = arena_->split(rest, end - begin);
        arena_->apply_to(middle, action);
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
    ImplicitTreap(const std::vector<Value>& values, const Value& identity, Combine combine,
                  std::uint64_t seed, Update update)
        : arena_(std::make_shared<Arena>(identity, std::move(combine), std::move(update), seed)) {
        arena_->nodes_.reserve(values.size() + 1);
        root_ = arena_->build(values);
    }

    struct Arena {
        struct Node : detail::LazyActionSlot<Update> {
            Node(const Value& value, std::uint64_t priority)
                : value(value), forward(value), backward(value), priority(priority) {}

            Value value, forward, backward;
            std::uint64_t priority;
            std::uint64_t generation = 1;
            std::size_t left = 0, right = 0, parent = 0, size = 1;
            bool reversed = false;
        };

        Arena(const Value& identity, Combine combine, Update update, std::uint64_t seed)
            : combine_(std::move(combine)), update_(std::move(update)), random_(seed) {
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
            const auto generation = nodes_[node].generation;
            if (generation == std::numeric_limits<std::uint64_t>::max()) {
                throw std::length_error("treap node generation exhausted");
            }
            nodes_[node] = Node(value, random_());
            nodes_[node].generation = generation + 1;
            free_ = next;
            return node;
        }

        void pull(std::size_t node) {
            auto& entry = nodes_[node];
            auto& left = nodes_[entry.left];
            auto& right = nodes_[entry.right];
            if (entry.left != 0) {
                left.parent = node;
            }
            if (entry.right != 0) {
                right.parent = node;
            }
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
                if constexpr (Update::enabled) {
                    entry.reverse_pending(update_, entry.size);
                }
            }
        }

        template <class U = Update, std::enable_if_t<U::enabled, int> = 0>
        void apply_to(std::size_t node, const Action& action) {
            if (node != 0) {
                auto& entry = nodes_[node];
                entry.apply(update_, action, entry.size, nodes_[entry.left].size,
                            entry.value, entry.forward, entry.backward);
            }
        }

        void push(std::size_t node) {
            auto& entry = nodes_[node];
            if (entry.reversed) {
                reverse_node(entry.left);
                reverse_node(entry.right);
                entry.reversed = false;
            }
            if constexpr (Update::enabled) {
                entry.push_pending(update_, entry.left, entry.right, nodes_[entry.left].size,
                                   [this](std::size_t child, const Action& action) { apply_to(child, action); });
            }
        }

        std::pair<std::size_t, std::size_t> split(std::size_t node, std::size_t count) {
            const auto [left, right] = split_nodes(node, count);
            nodes_[left].parent = 0;
            nodes_[right].parent = 0;
            return {left, right};
        }

        std::pair<std::size_t, std::size_t> split_nodes(std::size_t node, std::size_t count) {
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
                const auto [left, middle] = split_nodes(entry.left, count);
                entry.left = middle;
                pull(node);
                return {left, node};
            }
            const auto [middle, right] = split_nodes(entry.right, count - left_size - 1);
            entry.right = middle;
            pull(node);
            return {node, right};
        }

        std::size_t merge(std::size_t left, std::size_t right) {
            const auto root = merge_nodes(left, right);
            nodes_[root].parent = 0;
            return root;
        }

        std::size_t merge_nodes(std::size_t left, std::size_t right) {
            if (left == 0 || right == 0) {
                return left == 0 ? right : left;
            }
            if (nodes_[left].priority > nodes_[right].priority) {
                push(left);
                nodes_[left].right = merge_nodes(nodes_[left].right, right);
                pull(left);
                return left;
            }
            push(right);
            nodes_[right].left = merge_nodes(left, nodes_[right].left);
            pull(right);
            return right;
        }

        std::size_t node_at(std::size_t node, std::size_t position) {
            while (true) {
                push(node);
                const auto& entry = nodes_[node];
                const auto left_size = nodes_[entry.left].size;
                if (position == left_size) {
                    return node;
                }
                if (position < left_size) {
                    node = entry.left;
                } else {
                    position -= left_size + 1;
                    node = entry.right;
                }
            }
        }

        std::optional<std::size_t> position(std::size_t root, std::size_t node) {
            ancestors_.clear();
            for (auto at = node; at != 0; at = nodes_[at].parent) {
                ancestors_.push_back(at);
            }
            if (ancestors_.back() != root) {
                return std::nullopt;
            }
            for (auto it = ancestors_.rbegin(); it != ancestors_.rend(); ++it) {
                push(*it);
            }
            auto rank = nodes_[nodes_[node].left].size;
            for (std::size_t i = 1; i < ancestors_.size(); ++i) {
                const auto& parent = nodes_[ancestors_[i]];
                if (parent.right == ancestors_[i - 1]) {
                    rank += nodes_[parent.left].size + 1;
                }
            }
            return rank;
        }

        template <class Predicate>
        std::size_t prefix_length(std::size_t node, Predicate& predicate) {
            Value prefix = nodes_[0].forward;
            std::size_t length = 0;
            while (node != 0) {
                push(node);
                const auto& entry = nodes_[node];
                auto through = combine_(combine_(prefix, nodes_[entry.left].forward), entry.value);
                if (predicate(through)) {
                    prefix = std::move(through);
                    length += nodes_[entry.left].size + 1;
                    node = entry.right;
                } else {
                    node = entry.left;
                }
            }
            return length;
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

        std::size_t clone(const Arena& source, std::size_t node, std::size_t parent = 0) {
            if (node == 0) {
                return 0;
            }
            nodes_.push_back(source.nodes_[node]);
            const auto copy = nodes_.size() - 1;
            const auto left = clone(source, source.nodes_[node].left, copy);
            const auto right = clone(source, source.nodes_[node].right, copy);
            nodes_[copy].parent = parent;
            nodes_[copy].left = left;
            nodes_[copy].right = right;
            return copy;
        }

        void recycle(std::size_t node) noexcept {
            if (node != 0) {
                recycle(nodes_[node].left);
                recycle(nodes_[node].right);
                nodes_[node].size = 0;
                nodes_[node].left = free_;
                free_ = node;
            }
        }

        std::vector<Node> nodes_;
        std::vector<std::size_t> ancestors_;
        std::size_t free_ = 0;
        Combine combine_;
        Update update_;
        std::mt19937_64 random_;
    };

    ImplicitTreap(const std::shared_ptr<Arena>& arena, std::size_t root) : arena_(arena), root_(root) {}

    std::shared_ptr<Arena> arena_;
    std::size_t root_ = 0;
};

}  // namespace cp
#endif
