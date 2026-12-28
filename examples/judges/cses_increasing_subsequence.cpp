// SPDX-License-Identifier: MIT
#include <iostream>
#include <vector>

#include "dynamic-programming/longest_increasing_subsequence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    std::cout << cp::longest_increasing_subsequence(values).size() << '\n';
}
