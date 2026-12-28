// SPDX-License-Identifier: MIT
#ifndef CP_TREE_ISOMORPHISM_HPP
#define CP_TREE_ISOMORPHISM_HPP

#include <algorithm>
#include <cstddef>
#include <map>
#include <utility>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {
namespace tree_isomorphism_detail {

using Signatures = std::map<std::vector<std::size_t>, std::size_t>;

inline std::size_t classify(const AdjacencyList& tree, std::size_t root, Signatures& signatures) {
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
    return shape[root];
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

inline bool rooted_tree_isomorphic(
        const AdjacencyList& a, std::size_t a_root, const AdjacencyList& b, std::size_t b_root) {
    if (a.size() != b.size()) return false;
    tree_isomorphism_detail::Signatures signatures;
    const auto first = tree_isomorphism_detail::classify(a, a_root, signatures);
    return first == tree_isomorphism_detail::classify(b, b_root, signatures);
}

inline bool tree_isomorphic(const AdjacencyList& a, const AdjacencyList& b) {
    if (a.size() != b.size()) return false;
    if (a.empty()) return true;
    const auto first = tree_isomorphism_detail::centers(a);
    const auto second = tree_isomorphism_detail::centers(b);
    if (first.size() != second.size()) return false;
    tree_isomorphism_detail::Signatures signatures;
    const auto shape = tree_isomorphism_detail::classify(a, first.front(), signatures);
    for (auto root : second) {
        if (tree_isomorphism_detail::classify(b, root, signatures) == shape) return true;
    }
    return false;
}

}  // namespace cp
#endif
