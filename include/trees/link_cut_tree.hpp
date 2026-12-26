// SPDX-License-Identifier: MIT
#ifndef CP_LINK_CUT_TREE_HPP
#define CP_LINK_CUT_TREE_HPP

#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

// A dynamic forest with vertex values. Combine must be associative and identity neutral.
template <class Value, class Combine>
class LinkCutTree {
public:
    LinkCutTree(const std::vector<Value>& values, const Value& identity, Combine combine)
        : combine_(std::move(combine)) {
        nodes_.reserve(values.size() + 1);
        nodes_.emplace_back(identity);
        for (const auto& value : values) {
            nodes_.emplace_back(value);
        }
    }

    std::size_t size() const { return nodes_.size() - 1; }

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
        make_root(u);
        if (find_root(v) == u) {
            return false;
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
        make_root(u);
        access(v);
        if (nodes_[v].child[0] != u || nodes_[u].child[1] != 0) {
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
        make_root(u);
        if (find_root(v) != u) {
            return std::nullopt;
        }
        access(v);
        return nodes_[v].forward;
    }

private:
    struct Node {
        explicit Node(const Value& initial) : value(initial), forward(initial), backward(initial) {}

        Value value;
        Value forward;
        Value backward;
        std::size_t child[2]{};
        std::size_t parent = 0;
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
        node.forward = combine_(combine_(left.forward, node.value), right.forward);
        node.backward = combine_(combine_(right.backward, node.value), left.backward);
    }

    void reverse(std::size_t vertex) {
        if (vertex != 0) {
            auto& node = nodes_[vertex];
            std::swap(node.child[0], node.child[1]);
            std::swap(node.forward, node.backward);
            node.reversed = !node.reversed;
        }
    }

    void push(std::size_t vertex) {
        auto& node = nodes_[vertex];
        if (node.reversed) {
            reverse(node.child[0]);
            reverse(node.child[1]);
            node.reversed = false;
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

    void access(std::size_t vertex) {
        std::size_t preferred = 0;
        for (auto current = vertex; current != 0; current = nodes_[current].parent) {
            splay(current);
            // A detached right child keeps its parent as a path-parent.
            nodes_[current].child[1] = preferred;
            pull(current);
            preferred = current;
        }
        splay(vertex);
    }

    void make_root(std::size_t vertex) {
        access(vertex);
        reverse(vertex);
    }

    std::size_t find_root(std::size_t vertex) {
        access(vertex);
        push(vertex);
        while (nodes_[vertex].child[0] != 0) {
            vertex = nodes_[vertex].child[0];
            push(vertex);
        }
        splay(vertex);
        return vertex;
    }

    std::vector<Node> nodes_;
    std::vector<std::size_t> ancestors_;
    Combine combine_;
};

}  // namespace cp
#endif
