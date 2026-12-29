// SPDX-License-Identifier: MIT
#ifndef CP_TREE_ISOMORPHISM_HPP
#define CP_TREE_ISOMORPHISM_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <map>
#include <utility>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {
namespace tree_isomorphism_detail {

using Signatures = std::map<std::vector<std::size_t>, std::size_t>;

inline std::vector<std::size_t> classify(
        const AdjacencyList& tree, std::size_t root, Signatures& signatures) {
    assert(root < tree.size());
    const auto n = tree.size();
    std::vector<std::size_t> order{root}, parent(n, n), shape(n);
    parent[root] = root;
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto v = order[i];
        for (auto to : tree[v]) if (to != parent[v]) {
            parent[to] = v;
            order.push_back(to);
        }
    }
    std::vector<std::size_t> children;
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        const auto v = *it;
        children.clear();
        for (auto to : tree[v]) if (to != parent[v]) children.push_back(shape[to]);
        std::sort(children.begin(), children.end());
        shape[v] = signatures.try_emplace(children, signatures.size()).first->second;
    }
    return shape;
}

inline std::vector<std::size_t> centers(const AdjacencyList& tree) {
    std::vector<std::size_t> degree(tree.size()), leaves;
    for (std::size_t v = 0; v < tree.size(); ++v) {
        degree[v] = tree[v].size();
        if (degree[v] <= 1) leaves.push_back(v);
    }
    std::size_t begin = 0;
    while (tree.size() - begin > 2) {
        const auto end = leaves.size();
        while (begin < end) {
            for (auto to : tree[leaves[begin++]]) if (degree[to] > 1 && --degree[to] == 1) {
                leaves.push_back(to);
            }
        }
    }
    return {leaves.begin() + static_cast<std::ptrdiff_t>(begin), leaves.end()};
}

}  // namespace tree_isomorphism_detail

struct RootedSubtreeClasses {
    std::size_t count;
    std::vector<std::size_t> class_id;
};

// Labels are dense within one classification. The input is an undirected tree.
inline RootedSubtreeClasses classify_rooted_subtrees(const AdjacencyList& tree, std::size_t root) {
    if (tree.empty()) return {0, {}};
    tree_isomorphism_detail::Signatures signatures;
    auto classes = tree_isomorphism_detail::classify(tree, root, signatures);
    return {signatures.size(), std::move(classes)};
}

inline bool rooted_tree_isomorphic(
        const AdjacencyList& a, std::size_t a_root, const AdjacencyList& b, std::size_t b_root) {
    if (a.size() != b.size()) return false;
    tree_isomorphism_detail::Signatures signatures;
    const auto first = tree_isomorphism_detail::classify(a, a_root, signatures)[a_root];
    return first == tree_isomorphism_detail::classify(b, b_root, signatures)[b_root];
}

inline bool tree_isomorphic(const AdjacencyList& a, const AdjacencyList& b) {
    if (a.size() != b.size()) return false;
    if (a.empty()) return true;
    const auto first = tree_isomorphism_detail::centers(a);
    const auto second = tree_isomorphism_detail::centers(b);
    if (first.size() != second.size()) return false;
    tree_isomorphism_detail::Signatures signatures;
    const auto shape = tree_isomorphism_detail::classify(a, first.front(), signatures)[first.front()];
    for (auto root : second) {
        if (tree_isomorphism_detail::classify(b, root, signatures)[root] == shape) return true;
    }
    return false;
}

}  // namespace cp
#endif
