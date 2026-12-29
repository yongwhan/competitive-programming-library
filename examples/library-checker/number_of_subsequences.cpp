// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "strings/distinct_subsequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::size_t> values(n);
    for (auto& value : values) std::cin >> value;
    auto alphabet = values;
    std::sort(alphabet.begin(), alphabet.end());
    alphabet.erase(std::unique(alphabet.begin(), alphabet.end()), alphabet.end());
    for (auto& value : values) {
        value = static_cast<std::size_t>(std::lower_bound(alphabet.begin(), alphabet.end(), value) - alphabet.begin());
    }
    constexpr std::uint32_t modulus = 998244353;
    std::cout << cp::count_distinct_nonempty_subsequences(values, alphabet.size(), modulus) << '\n';
}
