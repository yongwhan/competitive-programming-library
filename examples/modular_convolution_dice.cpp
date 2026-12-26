// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    // Coefficient i counts how many faces show i. Each die has faces 1, 2, and 3.
    const std::vector<std::uint32_t> die{0, 1, 1, 1};
    const auto counts = cp::convolve_mod(die, die, 1'000'000'007);
    for (std::size_t sum = 2; sum < counts.size(); ++sum) {
        std::cout << sum << ' ' << counts[sum] << '\n';
    }
}
