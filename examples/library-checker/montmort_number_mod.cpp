// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/permutation_index.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::int64_t mod;
    if (!(std::cin >> n >> mod)) return 0;
    cp::for_each_derangement_count_mod(n, mod, [&](int size, std::int64_t count) {
        if (size != 0) std::cout << count << (size == n ? '\n' : ' ');
    });
}
