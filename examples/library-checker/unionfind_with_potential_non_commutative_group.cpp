// SPDX-License-Identifier: MIT
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

#include "data-structures/potential_constraints.hpp"

namespace {
using Matrix = std::array<std::uint32_t, 4>;
constexpr std::uint32_t mod = 998244353;

Matrix multiply(const Matrix& a, const Matrix& b) {
    Matrix result{};
    for (std::size_t i = 0; i < 2; ++i) {
        for (std::size_t j = 0; j < 2; ++j) {
            result[2 * i + j] = (std::uint64_t{a[2 * i]} * b[j] +
                                  std::uint64_t{a[2 * i + 1]} * b[j + 2]) % mod;
        }
    }
    return result;
}

Matrix inverse(const Matrix& a) {
    return {a[3], a[1] ? mod - a[1] : 0, a[2] ? mod - a[2] : 0, a[0]};
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<cp::PotentialQuery<Matrix>> queries(q);
    for (auto& [u, v, constraint] : queries) {
        int type;
        std::cin >> type >> u >> v;
        if (type == 0) {
            for (auto& value : constraint.emplace()) std::cin >> value;
        }
    }

    const auto accept = [](bool valid) { std::cout << valid << '\n'; };
    const auto report = [](const std::optional<Matrix>& result) {
        if (!result) {
            std::cout << "-1\n";
            return;
        }
        for (std::size_t i = 0; i < result->size(); ++i) {
            std::cout << (*result)[i] << (i + 1 == result->size() ? '\n' : ' ');
        }
    };
    cp::process_potential_queries(n, queries, Matrix{1, 0, 0, 1}, multiply, inverse, accept, report);
}
