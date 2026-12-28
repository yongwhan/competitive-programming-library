// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/prime_binomial.hpp"
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string prefix;
    if (!(std::cin >> n >> prefix)) return 0;
    int balance = 0;
    for (char c : prefix) {
        balance += c == '(' ? 1 : -1;
        if (balance < 0) {
            std::cout << "0\n";
            return 0;
        }
    }
    const int remaining = n - static_cast<int>(prefix.size());
    if (remaining < balance || (remaining - balance) % 2) {
        std::cout << "0\n";
        return 0;
    }
    constexpr std::uint32_t mod = 1'000'000'007;
    const cp::PrimeBinomial table(mod, remaining);
    const auto open = (remaining - balance) / 2;
    const auto reflected = open > 0 ? table.choose(remaining, open - 1) : 0;
    std::cout << (table.choose(remaining, open) + mod - reflected) % mod << '\n';
}
