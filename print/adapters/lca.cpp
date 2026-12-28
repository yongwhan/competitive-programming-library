// SPDX-License-Identifier: MIT
#include <iostream>
#include <vector>

#include "trees/heavy_path_layout.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    std::vector<std::vector<int>> tree(vertices);
    for (int i = 1; i < vertices; ++i) {
        int parent;
        std::cin >> parent;
        tree[i].push_back(parent);
        tree[parent].push_back(i);
    }
    cp::HeavyPathLayout ancestors(tree, 0);
    for (int i = 0; i < queries; ++i) {
        int a, b;
        std::cin >> a >> b;
        std::cout << ancestors.lca(a, b) << '\n';
    }
}
