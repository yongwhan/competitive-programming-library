// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "numerical-algorithms/mask_transforms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> frequency(n + 1);
    for (std::size_t i = 0, value; i < n; ++i) {
        std::cin >> value;
        ++frequency[value];
    }
    const auto counts = cp::exact_and_subset_counts<1'000'000'007>(std::move(frequency));
    for (std::size_t i = 0; i <= n; ++i) std::cout << counts[i] << (i == n ? '\n' : ' ');
}
