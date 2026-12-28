// SPDX-License-Identifier: MIT
#include <iostream>
#include <vector>

#include "graphs/degree_sequence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> degrees(n);
    for (auto& degree : degrees) std::cin >> degree;
    const auto edges = cp::realize_degree_sequence(degrees);
    if (!edges) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    std::cout << edges->size() << '\n';
    for (const auto& [first, second] : *edges) {
        std::cout << first + 1 << ' ' << second + 1 << '\n';
    }
}
