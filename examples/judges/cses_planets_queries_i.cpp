// SPDX-License-Identifier: MIT
#include <cstdint>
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
        int from;
        std::uint64_t steps;
        std::cin >> from >> steps;
        std::cout << graph.jump(from - 1, steps) + 1 << '\n';
    }
}
