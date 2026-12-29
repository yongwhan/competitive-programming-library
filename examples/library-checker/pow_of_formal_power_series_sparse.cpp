// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "numerical-algorithms/sparse_formal_power_series.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, k;
    std::uint64_t exponent;
    if (!(std::cin >> n >> k >> exponent)) return 0;
    cp::SparseSeries series(k);
    for (auto& [degree, coefficient] : series) std::cin >> degree >> coefficient;
    const auto result = cp::pow_sparse_formal_power_series(series, exponent, n);
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << result[i] << (i + 1 == n ? '\n' : ' ');
    }
}
