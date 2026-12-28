// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "dynamic-programming/longest_common_subsequence.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<int> a(n), b(m);
    for (auto& value : a) std::cin >> value;
    for (auto& value : b) std::cin >> value;
    const auto answer = cp::longest_common_subsequence(a, b);
    std::cout << answer.size() << '\n';
    if (answer.empty()) return 0;
    for (std::size_t i = 0; i < answer.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << answer[i];
    }
    std::cout << '\n';
}
