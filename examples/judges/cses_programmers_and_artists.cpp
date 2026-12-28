// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/partition_optimization.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t programmers, artists, n;
    std::cin >> programmers >> artists >> n;
    std::vector<std::pair<std::int64_t, std::int64_t>> skills(n);
    for (auto& [p, a] : skills) std::cin >> p >> a;
    std::cout << cp::best_disjoint_role_assignment(std::move(skills), programmers, artists) << '\n';
}
