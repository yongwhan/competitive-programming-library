// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "trees/lowest_common_ancestor.hpp"

namespace {
struct Version {
    std::size_t tail, length;
};
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t q;
    if (!(std::cin >> q)) return 0;
    cp::AdjacencyList push_tree(1);
    push_tree.reserve(q + 1);
    std::vector<std::uint32_t> values(1);
    values.reserve(q + 1);
    std::vector<Version> versions(q + 1), pops;
    for (std::size_t i = 1; i <= q; ++i) {
        int type, prior;
        std::cin >> type >> prior;
        const auto [tail, length] = versions[static_cast<std::size_t>(prior + 1)];
        if (type == 0) {
            std::uint32_t value;
            std::cin >> value;
            const auto node = push_tree.size();
            push_tree[tail].push_back(node);
            push_tree.push_back({tail});
            values.push_back(value);
            versions[i] = {node, length + 1};
        } else {
            pops.push_back({tail, length});
            versions[i] = {tail, length - 1};
        }
    }

    // A version is a suffix of the push history ending at its tail.
    const cp::LowestCommonAncestor ancestors(push_tree, 0);
    for (const auto [tail, length] : pops) {
        std::cout << values[*ancestors.kth_ancestor(tail, length - 1)] << '\n';
    }
}
