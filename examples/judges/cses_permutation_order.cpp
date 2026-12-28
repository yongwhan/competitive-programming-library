// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/permutation_index.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int type, n;
        std::cin >> type >> n;
        if (type == 1) {
            std::uint64_t rank;
            std::cin >> rank;
            const auto result = cp::permutation_from_rank(n, rank);
            for (int i = 0; i < n; ++i) std::cout << result[i] << (i + 1 == n ? '\n' : ' ');
        } else {
            std::vector<int> permutation(n);
            for (int& value : permutation) std::cin >> value;
            std::cout << cp::permutation_rank(permutation) << '\n';
        }
    }
}
