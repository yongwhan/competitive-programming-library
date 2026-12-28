// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "numerical-algorithms/packed_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, width;
    if (!(std::cin >> n >> width)) return 0;
    std::vector<std::uint32_t> words(n);
    for (auto& word : words) {
        std::string bits;
        std::cin >> bits;
        for (char bit : bits) word = (word << 1) | (bit - '0');
    }
    std::cout << cp::minimum_packed_hamming_distance(std::move(words)) << '\n';
}
