// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/sorted_greedy.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::int64_t tolerance;
    if (!(std::cin >> n >> m >> tolerance)) return 0;
    std::vector<std::int64_t> desired(n), available(m);
    for (auto& size : desired) std::cin >> size;
    for (auto& size : available) std::cin >> size;
    std::cout << cp::match_with_tolerance(std::move(desired), std::move(available), tolerance) << '\n';
}
