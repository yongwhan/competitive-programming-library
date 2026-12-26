// SPDX-License-Identifier: MIT
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#include "numerical-algorithms/convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    // Price i is coefficient i, with no zero-price items.
    std::vector<double> main_dishes(count + 1), side_dishes(count + 1);
    for (std::size_t i = 1; i <= count; ++i) {
        std::cin >> main_dishes[i] >> side_dishes[i];
    }
    const auto combinations = cp::convolve(main_dishes, side_dishes);
    for (std::size_t price = 1; price < combinations.size(); ++price) {
        std::cout << std::llround(combinations[price]) << '\n';
    }
}
