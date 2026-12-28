// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/scheduling.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int workers;
    if (!(std::cin >> n >> workers)) return 0;
    std::vector<cp::TimeInterval> intervals(n);
    for (auto& [first, second] : intervals) std::cin >> first >> second;
    std::cout << cp::maximum_half_open_schedule(std::move(intervals), workers) << '\n';
}
