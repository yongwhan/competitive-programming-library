// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "sorting-searching/monotone_search.hpp"

namespace {
bool power_exceeds(std::uint64_t base, unsigned exponent, std::uint64_t bound) {
    std::uint64_t product = 1;
    for (;;) {
        if (exponent % 2 != 0) {
            if (product > bound / base) return true;
            product *= base;
        }
        exponent /= 2;
        if (exponent == 0) return false;
        if (base > bound / base) return true;
        base *= base;
    }
}

std::uint64_t integer_root(std::uint64_t value, unsigned exponent) {
    if (value < 2 || exponent == 1) return value;
    // This power of two is strictly above the root, even at UINT64_MAX.
    const auto high = std::int64_t{1} << ((64 + exponent - 1) / exponent);
    return cp::monotone_detail::first_true(1, high, [&](std::int64_t base) {
        return power_exceeds(static_cast<std::uint64_t>(base), exponent, value);
    }) - 1;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t q;
    if (!(std::cin >> q)) return 0;
    for (std::size_t i = 0; i < q; ++i) {
        std::uint64_t value;
        unsigned exponent;
        std::cin >> value >> exponent;
        std::cout << integer_root(value, exponent) << '\n';
    }
}
