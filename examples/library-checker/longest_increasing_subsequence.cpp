// SPDX-License-Identifier: MIT
#include <iostream>
#include <vector>

#include "dynamic-programming/longest_increasing_subsequence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    if (!(std::cin >> count)) {
        return 0;
    }
    std::vector<int> values(count);
    for (auto& value : values) {
        std::cin >> value;
    }
    const auto indices = cp::longest_increasing_subsequence(values);
    std::cout << indices.size() << '\n';
    for (std::size_t i = 0; i < indices.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << indices[i];
    }
    std::cout << '\n';
}
