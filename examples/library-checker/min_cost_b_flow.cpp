// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "graphs/min_cost_flow.hpp"

// This judge can require an objective wider than 64 bits.
__extension__ using Wide = __int128;

std::string decimal(Wide value) {
    const bool negative = value < 0;
    std::string text;
    do {
        const auto digit = static_cast<int>(value % 10);
        text.push_back(static_cast<char>('0' + (digit < 0 ? -digit : digit)));
        value /= 10;
    } while (value != 0);
    if (negative) {
        text.push_back('-');
    }
    std::reverse(text.begin(), text.end());
    return text;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, arcs;
    if (!(std::cin >> vertices >> arcs)) {
        return 0;
    }
    std::vector<cp::MinCostFlow::Integer> supply(vertices);
    for (auto& amount : supply) {
        std::cin >> amount;
    }
    cp::MinCostFlow network(vertices);
    for (std::size_t i = 0; i < arcs; ++i) {
        std::size_t from, to;
        cp::MinCostFlow::Integer lower, upper, cost;
        std::cin >> from >> to >> lower >> upper >> cost;
        network.add_arc(from, to, lower, upper, cost);
    }

    const auto result = network.solve(std::move(supply));
    if (!result) {
        std::cout << "infeasible\n";
        return 0;
    }
    std::cout << decimal(network.total_cost<Wide>(*result)) << '\n';
    for (const auto potential : result->potential) {
        std::cout << potential << '\n';
    }
    for (const auto amount : result->flow) {
        std::cout << amount << '\n';
    }
}
