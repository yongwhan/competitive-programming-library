// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "introductory/constructive_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    const auto result = cp::equal_sum_partition(n);
    if (!result) {
        std::cout << "NO\n";
        return 0;
    }
    std::cout << "YES\n";
    const auto print = [](const auto& group) {
        std::cout << group.size() << '\n';
        for (std::size_t i = 0; i < group.size(); ++i) {
            std::cout << group[i] << (i + 1 == group.size() ? '\n' : ' ');
        }
    };
    print(result->first);
    print(result->second);
}
