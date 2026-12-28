// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/functional_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<int> next(n);
    for (auto& v : next) {
        std::cin >> v;
        --v;
    }
    const cp::FunctionalGraph graph(std::move(next));
    while (q-- > 0) {
        int from, to;
        std::cin >> from >> to;
        std::cout << graph.distance(from - 1, to - 1) << '\n';
    }
}
