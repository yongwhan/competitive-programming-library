// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/bounded_selection.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, x;
    std::cin >> n >> x;
    std::vector<cp::BoundedItem> items(n);
    for (auto& item : items) std::cin >> item.cost;
    for (auto& item : items) std::cin >> item.value;
    for (auto& item : items) std::cin >> item.copies;
    std::cout << cp::bounded_knapsack_value(x, items) << '\n';
}
