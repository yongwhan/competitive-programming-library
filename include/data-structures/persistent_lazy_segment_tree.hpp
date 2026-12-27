// SPDX-License-Identifier: MIT
#ifndef CP_PERSISTENT_LAZY_SEGMENT_TREE_HPP
#define CP_PERSISTENT_LAZY_SEGMENT_TREE_HPP

#include <cassert>
#include <cstddef>
#include <deque>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

// Root handles belong to this tree. Compose(newer, older) applies older first.
template <class Value, class Action, class Combine, class Map, class Compose>
class PersistentLazySegmentTree {
public:
    using Root = std::size_t;

    PersistentLazySegmentTree(const std::vector<Value>& values, Value identity, Combine combine,
                              Map map, Compose compose)
        : count_(values.size()), identity_(std::move(identity)), combine_(std::move(combine)),
          map_(std::move(map)), compose_(std::move(compose)) {
        if (count_ != 0) {
            initial_ = build(values, 0, count_);
        }
    }

    Root initial_root() const { return initial_; }

    Root apply(Root root, std::size_t begin, std::size_t end, const Action& action) {
        assert(begin <= end && end <= count_);
        if (begin == end) {
            return root;
        }
        return change({root, {}}, {root, action}, 0, count_, begin, end);
    }

    Root copy_range(Root destination, Root source, std::size_t begin, std::size_t end) {
        assert(begin <= end && end <= count_);
        if (begin == end || destination == source) {
            return destination;
        }
        return change({destination, {}}, {source, {}}, 0, count_, begin, end);
    }

    Value fold(Root root, std::size_t begin, std::size_t end) const {
        assert(begin <= end && end <= count_);
        return begin == end ? identity_ : fold({root, {}}, 0, count_, begin, end);
    }

private:
    struct Node {
        Root left, right;
        Value value;
        std::optional<Action> pending;
    };

    struct View {
        Root root;
        std::optional<Action> inherited;
    };

    std::optional<Action> combine_actions(const std::optional<Action>& newer,
                                          const std::optional<Action>& older) const {
        if (newer && older) {
            return compose_(*newer, *older);
        }
        return newer ? newer : older;
    }

    View child(const View& view, bool right) const {
        const auto& node = nodes_[view.root];
        return {right ? node.right : node.left, combine_actions(view.inherited, node.pending)};
    }

    Root append(Node node) {
        nodes_.push_back(std::move(node));
        return nodes_.size() - 1;
    }

    Root join(Root first, Root last) {
        return append({first, last, combine_(nodes_[first].value, nodes_[last].value), {}});
    }

    Root build(const std::vector<Value>& values, std::size_t left, std::size_t right) {
        if (right - left == 1) {
            return append({0, 0, values[left], {}});
        }
        const auto middle = left + (right - left) / 2;
        const auto first = build(values, left, middle);
        const auto last = build(values, middle, right);
        return join(first, last);
    }

    Root materialize(const View& view, std::size_t length) {
        if (!view.inherited) {
            return view.root;
        }
        auto node = nodes_[view.root];
        node.value = map_(*view.inherited, node.value, length);
        if (length > 1) {
            node.pending = combine_actions(view.inherited, node.pending);
        }
        return append(std::move(node));
    }

    // Outside the edited interval take the old destination; inside take the replacement view.
    Root change(const View& destination, const View& replacement, std::size_t left,
                std::size_t right, std::size_t begin, std::size_t end) {
        if (end <= left || right <= begin) {
            return materialize(destination, right - left);
        }
        if (begin <= left && right <= end) {
            return materialize(replacement, right - left);
        }
        const auto middle = left + (right - left) / 2;
        const auto first = change(child(destination, false), child(replacement, false),
                                  left, middle, begin, end);
        const auto last = change(child(destination, true), child(replacement, true),
                                 middle, right, begin, end);
        return join(first, last);
    }

    Value fold(const View& view, std::size_t left, std::size_t right,
               std::size_t begin, std::size_t end) const {
        if (end <= left || right <= begin) {
            return identity_;
        }
        if (begin <= left && right <= end) {
            const auto& value = nodes_[view.root].value;
            return view.inherited ? map_(*view.inherited, value, right - left) : value;
        }
        const auto middle = left + (right - left) / 2;
        const auto first = fold(child(view, false), left, middle, begin, end);
        const auto last = fold(child(view, true), middle, right, begin, end);
        return combine_(first, last);
    }

    std::size_t count_;
    Value identity_;
    Combine combine_;
    Map map_;
    Compose compose_;
    // Append versions without reallocating and copying the entire node pool.
    std::deque<Node> nodes_;
    Root initial_ = 0;
};

}  // namespace cp
#endif
