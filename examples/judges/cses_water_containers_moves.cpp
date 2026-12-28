// SPDX-License-Identifier: MIT
#include <array>
#include <cstddef>
#include <iostream>
#include <string_view>

#include "graphs/state_puzzles.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned a, b, target;
    std::cin >> a >> b >> target;
    const auto plan = cp::minimum_water_movement(a, b, target);
    if (!plan) {
        std::cout << "-1\n";
        return 0;
    }
    constexpr std::array<std::string_view, 6> labels{
        "FILL A", "FILL B", "EMPTY A", "EMPTY B", "MOVE A B", "MOVE B A"
    };
    std::cout << plan->moves.size() << ' ' << plan->cost << '\n';
    for (auto move : plan->moves) std::cout << labels[static_cast<std::size_t>(move)] << '\n';
}
