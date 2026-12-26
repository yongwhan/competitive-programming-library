// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "trees/link_cut_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    std::vector<std::int64_t> values(vertices);
    for (auto& value : values) {
        std::cin >> value;
    }
    cp::LinkCutTree forest(values, std::int64_t{0}, std::plus<>{});
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        forest.link(u, v);
    }

    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::cin >> type;
        if (type == 0) {
            std::size_t u, v, w, x;
            std::cin >> u >> v >> w >> x;
            forest.cut(u, v);
            forest.link(w, x);
        } else if (type == 1) {
            std::size_t vertex;
            std::int64_t increment;
            std::cin >> vertex >> increment;
            values[vertex] += increment;
            forest.set(vertex, values[vertex]);
        } else {
            std::size_t u, v;
            std::cin >> u >> v;
            std::cout << forest.path_fold(u, v).value() << '\n';
        }
    }
}
