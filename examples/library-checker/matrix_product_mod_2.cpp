// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "mathematics/binary_matrix_operations.hpp"

namespace {
cp::BinaryMatrix read_matrix(std::size_t rows, std::size_t columns) {
    cp::BinaryMatrix matrix(rows, columns);
    std::string row;
    for (std::size_t i = 0; i < rows; ++i) {
        std::cin >> row;
        for (std::size_t j = 0; j < columns; ++j) {
            if (row[j] == '1') matrix.set(i, j);
        }
    }
    return matrix;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m, k;
    if (!(std::cin >> n >> m >> k)) return 0;
    const auto a = read_matrix(n, m);
    const auto b = read_matrix(m, k);
    const auto result = cp::binary_product(a, b);
    std::string row(k, '0');
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < k; ++j) row[j] = result.test(i, j) ? '1' : '0';
        std::cout << row << '\n';
    }
}
