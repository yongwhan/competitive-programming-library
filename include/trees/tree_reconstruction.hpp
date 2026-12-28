// SPDX-License-Identifier: MIT
#ifndef CP_TREE_RECONSTRUCTION_HPP
#define CP_TREE_RECONSTRUCTION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// Decode a Prüfer code using labels 0..size+1.
inline std::vector<std::pair<std::size_t, std::size_t>> decode_prufer(
        const std::vector<std::size_t>& code) {
    const auto n = code.size() + 2;
    std::vector<std::size_t> degree(n, 1);
    for (auto v : code) ++degree[v];
    std::priority_queue<std::size_t, std::vector<std::size_t>, std::greater<std::size_t>> leaves;
    for (std::size_t v = 0; v < n; ++v) if (degree[v] == 1) leaves.push(v);
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    edges.reserve(n - 1);
    for (auto parent : code) {
        edges.emplace_back(leaves.top(), parent);
        leaves.pop();
        if (--degree[parent] == 1) leaves.push(parent);
    }
    const auto last = leaves.top();
    leaves.pop();
    edges.emplace_back(last, leaves.top());
    return edges;
}

// Recover postorder given valid preorder and inorder of labels 0..n-1.
inline std::vector<std::size_t> binary_tree_postorder(
        const std::vector<std::size_t>& preorder, const std::vector<std::size_t>& inorder) {
    const auto n = inorder.size();
    assert(preorder.size() == n);
    std::vector<std::size_t> position(n), output;
    for (std::size_t i = 0; i < n; ++i) position[inorder[i]] = i;
    struct Subtree { std::size_t root, begin, end; };
    std::vector<Subtree> pending;
    if (n != 0) pending.push_back({0, 0, n});
    output.reserve(n);
    while (!pending.empty()) {
        const auto [root, begin, end] = pending.back();
        pending.pop_back();
        const auto vertex = preorder[root], split = position[vertex];
        output.push_back(vertex);
        if (begin < split) pending.push_back({root + 1, begin, split});
        if (split + 1 < end) pending.push_back({root + 1 + split - begin, split + 1, end});
    }
    std::reverse(output.begin(), output.end());
    return output;
}

}  // namespace cp
#endif
