// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/mask_transforms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto maximum = *std::max_element(values.begin(), values.end());
    std::size_t size = 1;
    while (size <= maximum) size *= 2;
    std::vector<std::uint32_t> subsets(size);
    for (auto value : values) ++subsets[value];
    auto supersets = subsets;
    cp::subset_zeta_sum(subsets);
    cp::superset_zeta_sum(supersets);
    for (auto value : values) {
        const auto disjoint = subsets[(size - 1) ^ value];
        std::cout << subsets[value] << ' ' << supersets[value] << ' ' << n - disjoint << '\n';
    }
}
