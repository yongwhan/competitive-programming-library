// SPDX-License-Identifier: MIT
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "trees/link_cut_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    cp::LinkCutTree tree(std::vector<int>(vertices), 0, std::plus<>{});
    std::string type;
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t u;
        std::cin >> type >> u;
        --u;
        if (type == "cut") {
            tree.cut_parent(u);
        } else {
            std::size_t v;
            std::cin >> v;
            --v;
            if (type == "link") {
                tree.link_root(u, v);
            } else {
                std::cout << tree.lca(u, v).value() + 1 << '\n';
            }
        }
    }
}
