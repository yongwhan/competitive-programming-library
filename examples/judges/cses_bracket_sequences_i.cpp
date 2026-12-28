// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/prime_binomial.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned n;
    if (!(std::cin >> n)) return 0;
    if (n % 2) {
        std::cout << "0\n";
        return 0;
    }
    constexpr std::uint32_t mod = 1'000'000'007;
    const cp::PrimeBinomial table(mod, n);
    std::cout << (table.choose(n, n / 2) + mod - table.choose(n, n / 2 + 1)) % mod << '\n';
}
