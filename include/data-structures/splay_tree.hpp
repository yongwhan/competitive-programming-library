// SPDX-License-Identifier: MIT
#ifndef CP_SPLAY_TREE_HPP
#define CP_SPLAY_TREE_HPP

#include <cstddef>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

// An ordered set with order statistics. Compare must be a strict weak ordering.
template <class Key, class Compare = std::less<Key>>
class SplayTree {
public:
    explicit SplayTree(Compare compare = Compare{}) : compare_(std::move(compare)) {}

    std::size_t size() const { return nodes_[root_].size; }

    bool contains(const Key& key) {
        std::size_t last = 0;
        for (auto vertex = root_; vertex != 0;) {
            last = vertex;
            const auto& current = *nodes_[vertex].key;
            if (compare_(key, current)) {
                vertex = nodes_[vertex].child[0];
            } else if (compare_(current, key)) {
                vertex = nodes_[vertex].child[1];
            } else {
                splay(vertex);
                return true;
            }
        }
        if (last != 0) {
            splay(last);
        }
        return false;
    }

    bool insert(const Key& key) {
        if (contains(key)) {
            return false;
        }
        const bool take_left = root_ != 0 && compare_(key, *nodes_[root_].key);
        const auto vertex = allocate(key);
        if (root_ != 0) {
            // The last search placed a neighbor of the missing key at the root.
            const auto side = static_cast<std::size_t>(!take_left);
            const auto across = nodes_[root_].child[side];
            nodes_[vertex].child[side] = across;
            if (across != 0) {
                nodes_[across].parent = vertex;
            }
            nodes_[root_].child[side] = 0;
            nodes_[vertex].child[!side] = root_;
            nodes_[root_].parent = vertex;
            pull(root_);
        }
        root_ = vertex;
        pull(root_);
        return true;
    }

    bool erase(const Key& key) {
        if (!contains(key)) {
            return false;
        }
        const auto left = nodes_[root_].child[0];
        const auto right = nodes_[root_].child[1];
        free_.push_back(root_);
        auto& removed = nodes_[root_];
        removed.key.reset();
        removed.child[0] = removed.child[1] = 0;
        removed.size = 0;
        if (right != 0) {
            nodes_[right].parent = 0;
        }
        if (left == 0) {
            root_ = right;
            return true;
        }

        root_ = left;
        nodes_[left].parent = 0;
        auto last = left;
        while (nodes_[last].child[1] != 0) {
            last = nodes_[last].child[1];
        }
        splay(last);
        nodes_[root_].child[1] = right;
        if (right != 0) {
            nodes_[right].parent = root_;
        }
        pull(root_);
        return true;
    }

    // k is zero-based in comparator order.
    std::optional<Key> kth(std::size_t k) {
        if (k >= size()) {
            return std::nullopt;
        }
        auto vertex = root_;
        while (true) {
            const auto left = nodes_[vertex].child[0];
            const auto left_size = nodes_[left].size;
            if (k == left_size) {
                splay(vertex);
                return nodes_[vertex].key;
            }
            if (k < left_size) {
                vertex = left;
            } else {
                k -= left_size + 1;
                vertex = nodes_[vertex].child[1];
            }
        }
    }

    std::size_t rank(const Key& key) { return count_before(key, false); }

    std::size_t count_through(const Key& key) { return count_before(key, true); }

    std::optional<Key> lower_bound(const Key& key) { return kth(rank(key)); }

    std::optional<Key> floor(const Key& key) {
        const auto count = count_through(key);
        return count == 0 ? std::nullopt : kth(count - 1);
    }

private:
    struct Node {
        std::optional<Key> key;
        std::size_t child[2]{};
        std::size_t parent = 0;
        std::size_t size = 0;
    };

    std::size_t allocate(const Key& key) {
        if (!free_.empty()) {
            const auto vertex = free_.back();
            nodes_[vertex].key.emplace(key);
            free_.pop_back();
            return vertex;
        }
        nodes_.push_back(Node{key});
        return nodes_.size() - 1;
    }

    std::size_t count_before(const Key& key, bool inclusive) {
        std::size_t count = 0;
        std::size_t last = 0;
        for (auto vertex = root_; vertex != 0;) {
            last = vertex;
            const auto& current = *nodes_[vertex].key;
            if (compare_(current, key) || (inclusive && !compare_(key, current))) {
                count += nodes_[nodes_[vertex].child[0]].size + 1;
                vertex = nodes_[vertex].child[1];
            } else {
                vertex = nodes_[vertex].child[0];
            }
        }
        if (last != 0) {
            splay(last);
        }
        return count;
    }

    void pull(std::size_t vertex) {
        auto& node = nodes_[vertex];
        node.size = nodes_[node.child[0]].size + 1 + nodes_[node.child[1]].size;
    }

    void rotate(std::size_t vertex) {
        const auto parent = nodes_[vertex].parent;
        const auto grand = nodes_[parent].parent;
        const bool right_child = nodes_[parent].child[1] == vertex;
        const auto middle = nodes_[vertex].child[!right_child];

        if (grand != 0) {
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
        while (nodes_[vertex].parent != 0) {
            const auto parent = nodes_[vertex].parent;
            const auto grand = nodes_[parent].parent;
            if (grand != 0) {
                const bool same_direction = (nodes_[parent].child[1] == vertex) ==
                                            (nodes_[grand].child[1] == parent);
                rotate(same_direction ? parent : vertex);
            }
            rotate(vertex);
        }
        root_ = vertex;
    }

    std::vector<Node> nodes_{1};
    std::vector<std::size_t> free_;
    std::size_t root_ = 0;
    Compare compare_;
};

}  // namespace cp
#endif
