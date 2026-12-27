// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LOWEST_COMMON_ANCESTOR_HPP
#define CP_PRINT_LOWEST_COMMON_ANCESTOR_HPP
#include <algorithm>
#include <utility>
#include <vector>
#include "data-structures/sparse_table.hpp"

namespace cp {
struct LowestCommonAncestor {
    using Pair = std::pair<int, int>;
    std::vector<int> time;
    SparseTable<Pair> parents;

    template<class Tree>
    LowestCommonAncestor(const Tree& tree, int root)
        : time(tree.size()), parents(visit(tree, root)) {}

    template<class Tree>
    std::vector<Pair> visit(const Tree& tree, int root) {
        std::vector<Pair> stack{{root, root}}, edges;
        int next = 0;
        while (!stack.empty()) {
            auto [v, p] = stack.back();
            stack.pop_back();
            time[v] = next++;
            if (v != root) edges.emplace_back(time[p], p);
            for (int u : tree[v]) if (u != p) stack.emplace_back(u, v);
        }
        return edges;
    }

    int lca(int a, int b) const {
        if (a == b) return a;
        auto [l, r] = std::minmax(time[a], time[b]);
        return parents.fold(l, r).second;
    }
};
} // namespace cp
#endif
