// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/divisibility_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint32_t> a(n + 1), b(n + 1);
    for (std::size_t i = 1; i <= n; ++i) std::cin >> a[i];
    for (std::size_t i = 1; i <= n; ++i) std::cin >> b[i];
    const auto result = cp::divisibility_convolution(
        std::move(a), std::move(b), cp::DivisibilityConvolution::Lcm);
    for (std::size_t i = 1; i <= n; ++i) {
        std::cout << result[i] << (i == n ? '\n' : ' ');
    }
}
