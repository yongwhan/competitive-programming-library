// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::int64_t> prices(n);
    for (auto& price : prices) std::cin >> price;
    cp::BudgetMultiset tickets(prices);
    for (int i = 0; i < m; ++i) {
        std::int64_t budget;
        std::cin >> budget;
        std::cout << tickets.remove_at_most(budget).value_or(-1) << '\n';
    }
}
