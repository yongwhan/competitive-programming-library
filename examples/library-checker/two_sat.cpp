// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "graphs/two_sat.hpp"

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
        return cp::TwoSat::Literal{static_cast<std::size_t>(index - 1), signed_index > 0};
    };

    cp::TwoSat solver(variables);
    for (std::size_t i = 0; i < clauses; ++i) {
        int first, second, end;
        std::cin >> first >> second >> end;
        solver.add_clause(literal(first), literal(second));
    }

    const auto assignment = solver.solve();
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
