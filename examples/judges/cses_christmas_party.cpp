// SPDX-License-Identifier: MIT
#include <iostream>

#include "mathematics/permutation_index.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::cout << cp::derangement_count_mod(n, 1'000'000'007) << '\n';
}
