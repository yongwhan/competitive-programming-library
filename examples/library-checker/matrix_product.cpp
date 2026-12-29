// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/modular_matrix.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;
using Matrix = cp::ModularMatrix<mod>;

// Copy one rectangular tile into a zero-padded square for the shared kernel.
Matrix tile(const std::vector<std::uint32_t>& entries, std::size_t stride,
            std::size_t row, std::size_t col, std::size_t height,
            std::size_t width, std::size_t block) {
    Matrix result(block);
    for (std::size_t i = 0; i < height; ++i) {
        for (std::size_t j = 0; j < width; ++j) {
            result(i, j) = entries[(row + i) * stride + col + j];
        }
    }
    return result;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m, k;
    if (!(std::cin >> n >> m >> k)) return 0;
    std::vector<std::uint32_t> left(n * m), right(m * k), result(n * k);
    for (auto& value : left) std::cin >> value;
    for (auto& value : right) std::cin >> value;

    const auto block = std::min<std::size_t>(128, std::min({n, m, k}));
    // Avoid tiny square allocations on vector-shaped inputs.
    const auto block_size = std::max<std::size_t>(block, 16);
    for (std::size_t i = 0; i < n; i += block_size) {
        const auto height = std::min(block_size, n - i);
        for (std::size_t s = 0; s < m; s += block_size) {
            const auto inner = std::min(block_size, m - s);
            const auto a = tile(left, m, i, s, height, inner, block_size);
            for (std::size_t j = 0; j < k; j += block_size) {
                const auto width = std::min(block_size, k - j);
                const auto b = tile(right, k, s, j, inner, width, block_size);
                const auto product = a * b;
                for (std::size_t r = 0; r < height; ++r) {
                    for (std::size_t c = 0; c < width; ++c) {
                        auto& value = result[(i + r) * k + j + c];
                        value = (value + product(r, c)) % mod;
                    }
                }
            }
        }
    }
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < k; ++j) {
            std::cout << result[i * k + j] << (j + 1 == k ? '\n' : ' ');
        }
    }
}
