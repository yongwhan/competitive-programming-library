// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/binary_elimination.hpp"

namespace {
std::vector<std::uint32_t> read_basis() {
    std::size_t size;
    std::cin >> size;
    std::vector<std::uint32_t> basis(size);
    for (auto& value : basis) std::cin >> value;
    return basis;
}

std::vector<std::uint32_t> intersection(const std::vector<std::uint32_t>& x,
                                        const std::vector<std::uint32_t>& y) {
    constexpr std::size_t bits = 30;
    cp::BinaryMatrix combined(x.size() + y.size(), 2 * bits);
    for (std::size_t i = 0; i < x.size(); ++i) {
        for (std::size_t j = 0; j < bits; ++j) {
            if (((x[i] >> j) & 1U) == 0) continue;
            combined.set(i, j);
            combined.set(i, bits + j);
        }
    }
    for (std::size_t i = 0; i < y.size(); ++i) {
        for (std::size_t j = 0; j < bits; ++j) {
            if ((y[i] >> j) & 1U) combined.set(x.size() + i, j);
        }
    }

    // The zero rows on the left encode equal sums from the two input bases.
    // Their right halves form a basis since the input bases are independent.
    const auto rank = combined.reduce(bits).size();
    std::vector<std::uint32_t> result(combined.rows() - rank);
    for (std::size_t i = rank; i < combined.rows(); ++i) {
        for (std::size_t j = 0; j < bits; ++j) {
            if (combined.test(i, bits + j)) result[i - rank] |= std::uint32_t{1} << j;
        }
    }
    return result;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cases;
    if (!(std::cin >> cases)) return 0;
    while (cases-- > 0) {
        const auto x = read_basis();
        const auto y = read_basis();
        const auto basis = intersection(x, y);
        std::cout << basis.size();
        for (const auto value : basis) std::cout << ' ' << value;
        std::cout << '\n';
    }
}
