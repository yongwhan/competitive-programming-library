// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/solve_two_sat.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t people, toppings;
    if (!(std::cin >> people >> toppings)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> clauses;
    clauses.reserve(people);
    for (std::size_t i = 0; i < people; ++i) {
        char a, b;
        std::size_t x, y;
        std::cin >> a >> x >> b >> y;
        clauses.emplace_back(2 * (x - 1) + (a == '-'), 2 * (y - 1) + (b == '-'));
    }
    const auto answer = cp::solve_two_sat(toppings, clauses);
    if (!answer) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (std::size_t i = 0; i < toppings; ++i) {
        std::cout << ((*answer)[i] ? '+' : '-') << (i + 1 == toppings ? '\n' : ' ');
    }
}
