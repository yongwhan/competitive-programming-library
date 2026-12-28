// SPDX-License-Identifier: MIT
#include <iostream>

#include "mathematics/permutation_index.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int queries;
    if (!(std::cin >> queries)) return 0;
    while (queries--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << cp::josephus_step_two(n, k) << '\n';
    }
}
