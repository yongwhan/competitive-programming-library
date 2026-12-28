// SPDX-License-Identifier: MIT
#include <array>
#include <cstdint>
#include <iostream>
#include "mathematics/prime_binomial.hpp"
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    constexpr std::uint32_t mod = 1'000'000'007;
    const cp::PrimeBinomial table(mod, text.size());
    std::array<int, 26> count{};
    for (char c : text) ++count[c - 'a'];
    std::uint64_t answer = 1;
    auto remaining = text.size();
    for (const auto frequency : count) {
        answer = answer * table.choose(remaining, frequency) % mod;
        remaining -= frequency;
    }
    std::cout << answer << '\n';
}
