// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "sorting-searching/prefix_averages.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<int> first(n), second(n);
    for (auto& value : first) std::cin >> value;
    for (auto& value : second) std::cin >> value;
    const auto [a, b] = cp::maximum_average_prefix_pair(first, second);
    std::cout << a << ' ' << b << '\n';
}
