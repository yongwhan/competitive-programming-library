// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/bellman_ford.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t variables, constraints;
    if (!(std::cin >> variables >> constraints)) {
        return 0;
    }
    std::vector<cp::BellmanFordEdge> edges;
    edges.reserve(constraints);
    for (std::size_t i = 0; i < constraints; ++i) {
        std::size_t lhs, rhs;
        std::int64_t bound;
        std::cin >> lhs >> rhs >> bound;
        edges.push_back({rhs - 1, lhs - 1, bound});
    }
    const auto solution = cp::difference_constraints(variables, edges);
    if (!solution) {
        std::cout << "NO\n";
        return 0;
    }
    for (std::size_t i = 0; i < variables; ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << (*solution)[i];
    }
    std::cout << '\n';
}
