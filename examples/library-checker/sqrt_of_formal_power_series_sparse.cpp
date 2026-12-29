// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "numerical-algorithms/sparse_formal_power_series.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, k;
    if (!(std::cin >> n >> k)) return 0;
    cp::SparseSeries series(k);
    for (auto& [degree, coefficient] : series) std::cin >> degree >> coefficient;
    const auto result = cp::sqrt_sparse_formal_power_series(series, n);
    if (!result) {
        std::cout << "-1\n";
        return 0;
    }
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << (*result)[i] << (i + 1 == n ? '\n' : ' ');
    }
}
