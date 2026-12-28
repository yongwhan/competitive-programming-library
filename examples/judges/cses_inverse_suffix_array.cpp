// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "strings/suffix_array.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t size;
    if (!(std::cin >> size)) return 0;
    std::vector<std::size_t> order(size);
    for (auto& index : order) {
        std::cin >> index;
        --index;
    }
    const auto text = cp::lowercase_string_from_suffix_array(order);
    std::cout << (text ? *text : "-1") << '\n';
}
