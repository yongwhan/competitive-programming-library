// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;

std::vector<std::uint32_t> falling_factorial(std::size_t start, std::size_t end) {
    if (end - start <= 24) {
        std::vector<std::uint32_t> product{1};
        for (auto i = start; i < end; ++i) {
            const std::uint64_t constant = i == 0 ? 0 : mod - i;
            product.push_back(0);
            for (auto j = product.size() - 1; j > 0; --j) {
                product[j] = (product[j - 1] + constant * product[j]) % mod;
            }
            product[0] = constant * product[0] % mod;
        }
        return product;
    }
    const auto middle = start + (end - start) / 2;
    return cp::convolve_mod(falling_factorial(start, middle), falling_factorial(middle, end));
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    const auto coefficients = falling_factorial(0, n);
    for (std::size_t i = 0; i <= n; ++i) {
        std::cout << coefficients[i] << (i == n ? '\n' : ' ');
    }
}
