// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/additional_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::uint32_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::square_product_subset_count<1'000'000'007>(values) << '\n';
}
