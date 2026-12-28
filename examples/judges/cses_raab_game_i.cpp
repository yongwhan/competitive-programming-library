// SPDX-License-Identifier: MIT
#include <iostream>

#include "introductory/constructive_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int n, a, b;
        std::cin >> n >> a >> b;
        const auto result = cp::raab_card_orders(n, a, b);
        if (!result) {
            std::cout << "NO\n";
            continue;
        }
        std::cout << "YES\n";
        for (int i = 0; i < n; ++i) std::cout << result->first[i] << (i + 1 == n ? '\n' : ' ');
        for (int i = 0; i < n; ++i) std::cout << result->second[i] << (i + 1 == n ? '\n' : ' ');
    }
}
