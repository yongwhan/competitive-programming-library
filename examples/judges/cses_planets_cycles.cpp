// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/functional_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<int> next(n);
    for (auto& v : next) {
        std::cin >> v;
        --v;
    }
    const cp::FunctionalGraph graph(std::move(next));
    for (int v = 0; v < n; ++v) {
        if (v != 0) {
            std::cout << ' ';
        }
        std::cout << graph.orbit_size(v);
    }
    std::cout << '\n';
}
