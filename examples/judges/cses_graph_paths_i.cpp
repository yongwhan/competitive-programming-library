// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/modular_matrix.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, edges;
    std::uint64_t length;
    if (!(std::cin >> n >> edges >> length)) {
        return 0;
    }
    constexpr std::uint32_t modulus = 1'000'000'007;
    cp::ModularMatrix<modulus> graph(n);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        auto& count = graph(u - 1, v - 1);
        count = (count + 1) % modulus;
    }
    std::cout << graph.pow(length)(0, n - 1) << '\n';
}
