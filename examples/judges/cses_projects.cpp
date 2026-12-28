// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "dynamic-programming/interval_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::WeightedClosedInterval> projects(n);
    for (auto& [begin, end, reward] : projects) std::cin >> begin >> end >> reward;
    std::cout << cp::maximum_closed_interval_reward(std::move(projects)) << '\n';
}
