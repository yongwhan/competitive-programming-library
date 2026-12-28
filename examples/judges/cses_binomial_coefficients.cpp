// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iostream>
#include "mathematics/prime_binomial.hpp"
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    unsigned limit = 0;
    std::vector<std::pair<unsigned, unsigned>> queries(n);
    for (auto& [a, b] : queries) {
        std::cin >> a >> b;
        limit = std::max(limit, a);
    }
    const cp::PrimeBinomial table(1'000'000'007, limit);
    for (const auto& [a, b] : queries) std::cout << table.choose(a, b) << '\n';
}
