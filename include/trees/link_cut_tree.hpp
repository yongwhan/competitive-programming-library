// SPDX-License-Identifier: MIT
#ifndef CP_LINK_CUT_TREE_HPP
#define CP_LINK_CUT_TREE_HPP

#include <cassert>
#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "data-structures/lazy_action.hpp"

namespace cp {

// A dynamic forest with vertex values. Combine must be associative and identity neutral.
template <class Value, class Combine, class Update = detail::NoLazyAction>
class LinkCutTree {
public:
    using Action = typename Update::Action;

    LinkCutTree(const std::vector<Value>& values, const Value& identity, Combine combine, Update update = Update{})
        : combine_(std::move(combine)), update_(std::move(update)) {
        nodes_.reserve(values.size() + 1);
        nodes_.emplace_back(identity);
        nodes_[0].length = 0;
        for (const auto& value : values) {
            nodes_.emplace_back(value);
        }
    }

    std::size_t size() const { return nodes_.size() - 1; }

    // Adds an isolated vertex without changing existing vertex indices.
    std::size_t add_vertex(const Value& value) {
        const auto vertex = size();
        nodes_.emplace_back(value);
        return vertex;
    }

    void reroot(std::size_t vertex) { make_root(index(vertex)); }

    std::size_t root(std::size_t vertex) { return find_root(index(vertex)) - 1; }

    std::optional<std::size_t> parent(std::size_t vertex) {
        vertex = index(vertex);
        access(vertex);
        const auto ancestors = nodes_[vertex].child[0];
        if (ancestors == 0) {
            return std::nullopt;
        }
        return splay_extreme(ancestors, true) - 1;
    }

    // Attaches a component root below parent without rerooting either component.
    bool link_root(std::size_t child, std::size_t parent) {
        child = index(child);
        parent = index(parent);
        access(child);
        if (nodes_[child].child[0] != 0 || find_root(parent) == child) {
            return false;
        }
        nodes_[child].parent = parent;
        return true;
    }

    bool cut_parent(std::size_t vertex) {
        vertex = index(vertex);
        access(vertex);
        const auto ancestors = nodes_[vertex].child[0];
        if (ancestors == 0) {
            return false;
        }
        nodes_[ancestors].parent = 0;
        nodes_[vertex].child[0] = 0;
        pull(vertex);
        return true;
    }

    std::optional<std::size_t> lca(std::size_t u, std::size_t v) {
        if (!connected(u, v)) {
            return std::nullopt;
        }
        access(index(u));
        return access(index(v)) - 1;
    }

    bool is_ancestor(std::size_t ancestor, std::size_t vertex) {
        return lca(ancestor, vertex) == ancestor;
    }

    bool connected(std::size_t u, std::size_t v) {
        u = index(u);
        v = index(v);
        if (u == v) {
            return true;
        }
        const auto root = find_root(u);
        return root == find_root(v);
    }

    // Adds an edge only if it joins two different components.
    bool link(std::size_t u, std::size_t v) {
        u = index(u);
        v = index(v);
        const auto u_root = find_root(u);
        if (find_root(v) == u_root) {
            return false;
        }
        if (u != u_root) {
            make_root(u);
        }
        nodes_[u].parent = v;
        return true;
    }

    // Removes an existing direct edge. A longer path is left intact.
    bool cut(std::size_t u, std::size_t v) {
        u = index(u);
        v = index(v);
        if (u == v) {
            return false;
        }
        const auto u_root = find_root(u);
        if (u != u_root) {
            make_root(u);
        }
        access(v);
        if (nodes_[v].child[0] != u || nodes_[u].child[1] != 0) {
            if (u != u_root) {
                make_root(u_root);
            }
            return false;
        }
        nodes_[v].child[0] = 0;
        nodes_[u].parent = 0;
        pull(v);
        return true;
    }

    void set(std::size_t vertex, const Value& value) {
        vertex = index(vertex);
        access(vertex);
        nodes_[vertex].value = value;
        pull(vertex);
    }

    // Includes both endpoints and preserves the order from u to v.
    std::optional<Value> path_fold(std::size_t u, std::size_t v) {
        u = index(u);
        v = index(v);
        const auto original_root = expose_path(u, v);
        if (original_root == 0) {
            return std::nullopt;
        }
        auto value = nodes_[v].forward;
        if (u != original_root) {
            make_root(original_root);
        }
        return value;
    }

    // Updates both endpoints and every vertex between them. Returns false across components.
    template <class U = Update, std::enable_if_t<U::enabled, int> = 0>
    bool apply_path(std::size_t u, std::size_t v, const Action& action) {
        u = index(u);
        v = index(v);
        const auto original_root = expose_path(u, v);
        if (original_root == 0) {
            return false;
        }
        apply_to(v, action);
        if (u != original_root) {
            make_root(original_root);
        }
        return true;
    }

private:
    struct Node : detail::LazyActionSlot<Update> {
        explicit Node(const Value& initial) : value(initial), forward(initial), backward(initial) {}

        Value value;
        Value forward;
        Value backward;
        std::size_t child[2]{};
        std::size_t parent = 0;
        std::size_t length = 1;
        bool reversed = false;
    };

    std::size_t index(std::size_t vertex) const {
        assert(vertex < size());
        return vertex + 1;
    }

    bool is_auxiliary_root(std::size_t vertex) const {
        const auto parent = nodes_[vertex].parent;
        return nodes_[parent].child[0] != vertex && nodes_[parent].child[1] != vertex;
    }

    void pull(std::size_t vertex) {
        auto& node = nodes_[vertex];
        const auto& left = nodes_[node.child[0]];
        const auto& right = nodes_[node.child[1]];
        if constexpr (Update::enabled) {
            node.length = 1 + left.length + right.length;
        }
        node.forward = combine_(combine_(left.forward, node.value), right.forward);
        node.backward = combine_(combine_(right.backward, node.value), left.backward);
    }

    void reverse(std::size_t vertex) {
        if (vertex != 0) {
            auto& node = nodes_[vertex];
            std::swap(node.child[0], node.child[1]);
            std::swap(node.forward, node.backward);
            node.reversed = !node.reversed;
            if constexpr (Update::enabled) {
                node.reverse_pending(update_, node.length);
            }
        }
    }

    template <class U = Update, std::enable_if_t<U::enabled, int> = 0>
    void apply_to(std::size_t vertex, const Action& action) {
        if (vertex != 0) {
            auto& node = nodes_[vertex];
            node.apply(update_, action, node.length, nodes_[node.child[0]].length,
                       node.value, node.forward, node.backward);
        }
    }

    void push(std::size_t vertex) {
        auto& node = nodes_[vertex];
        if (node.reversed) {
            reverse(node.child[0]);
            reverse(node.child[1]);
            node.reversed = false;
        }
        if constexpr (Update::enabled) {
            node.push_pending(update_, node.child[0], node.child[1], nodes_[node.child[0]].length,
                              [this](std::size_t child, const Action& action) { apply_to(child, action); });
        }
    }

    void rotate(std::size_t vertex) {
        const auto parent = nodes_[vertex].parent;
        const auto grand = nodes_[parent].parent;
        const bool right_child = nodes_[parent].child[1] == vertex;
        const auto middle = nodes_[vertex].child[!right_child];

        if (!is_auxiliary_root(parent)) {
            nodes_[grand].child[nodes_[grand].child[1] == parent] = vertex;
        }
        nodes_[vertex].parent = grand;
        nodes_[parent].child[right_child] = middle;
        if (middle != 0) {
            nodes_[middle].parent = parent;
        }
        nodes_[vertex].child[!right_child] = parent;
        nodes_[parent].parent = vertex;
        pull(parent);
        pull(vertex);
    }

    void splay(std::size_t vertex) {
        ancestors_.clear();
        ancestors_.push_back(vertex);
        while (!is_auxiliary_root(ancestors_.back())) {
            ancestors_.push_back(nodes_[ancestors_.back()].parent);
        }
        for (auto it = ancestors_.rbegin(); it != ancestors_.rend(); ++it) {
            push(*it);
        }

        while (!is_auxiliary_root(vertex)) {
            const auto parent = nodes_[vertex].parent;
            if (!is_auxiliary_root(parent)) {
                const auto grand = nodes_[parent].parent;
                const bool same_direction = (nodes_[parent].child[1] == vertex) ==
                                            (nodes_[grand].child[1] == parent);
                rotate(same_direction ? parent : vertex);
            }
            rotate(vertex);
        }
    }

    std::size_t access(std::size_t vertex) {
        std::size_t preferred = 0;
        for (auto current = vertex; current != 0; current = nodes_[current].parent) {
            splay(current);
            // A detached right child keeps its parent as a path-parent.
            nodes_[current].child[1] = preferred;
            pull(current);
            preferred = current;
        }
        splay(vertex);
        // After exposing another path in this component, this is their intersection.
        return preferred;
    }

    void make_root(std::size_t vertex) {
        access(vertex);
        reverse(vertex);
    }

    std::size_t find_root(std::size_t vertex) {
        access(vertex);
        return splay_extreme(vertex, false);
    }

    std::size_t splay_extreme(std::size_t vertex, bool right) {
        push(vertex);
        while (nodes_[vertex].child[right] != 0) {
            vertex = nodes_[vertex].child[right];
            push(vertex);
        }
        splay(vertex);
        return vertex;
    }

    // Expose u..v and return its previous represented root, or zero if disconnected.
    std::size_t expose_path(std::size_t u, std::size_t v) {
        const auto original_root = find_root(u);
        if (find_root(v) != original_root) {
            return 0;
        }
        if (u != original_root) {
            make_root(u);
        }
        access(v);
        return original_root;
    }

    std::vector<Node> nodes_;
    std::vector<std::size_t> ancestors_;
    Combine combine_;
    Update update_;
};

}  // namespace cp
#endif
