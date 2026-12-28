// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "graphs/solve_two_sat.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string problem, format;
    std::size_t variables, clauses;
    if (!(std::cin >> problem >> format >> variables >> clauses)) {
        return 0;
    }

    const auto literal = [](int signed_index) {
        const auto index = signed_index > 0 ? signed_index : -signed_index;
        return 2*static_cast<std::size_t>(index - 1) + (signed_index < 0);
    };

    std::vector<std::pair<std::size_t,std::size_t>> formula;
    formula.reserve(clauses);
    for (std::size_t i = 0; i < clauses; ++i) {
        int first, second, end;
        std::cin >> first >> second >> end;
        formula.emplace_back(literal(first), literal(second));
    }

    const auto assignment = cp::solve_two_sat(variables,formula);
    if (!assignment) {
        std::cout << "s UNSATISFIABLE\n";
        return 0;
    }
    std::cout << "s SATISFIABLE\nv";
    for (std::size_t i = 0; i < variables; ++i) {
        const auto signed_index = static_cast<int>(i + 1);
        std::cout << ' ' << ((*assignment)[i] ? signed_index : -signed_index);
    }
    std::cout << " 0\n";
}
