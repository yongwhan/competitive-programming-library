// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "introductory/constructive_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    const auto result = cp::nonconsecutive_permutation(n);
    if (!result) {
        std::cout << "NO SOLUTION\n";
        return 0;
    }
    for (std::size_t i = 0; i < result->size(); ++i) {
        std::cout << (*result)[i] << (i + 1 == result->size() ? '\n' : ' ');
    }
}
