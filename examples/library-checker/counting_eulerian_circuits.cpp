// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/modular_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> edges(m);
    std::vector<std::size_t> in(n), out(n);
    for (auto& [from, to] : edges) {
        std::cin >> from >> to;
        ++out[from];
        ++in[to];
    }
    if (in != out) {
        std::cout << "0\n";
        return 0;
    }

    constexpr std::uint32_t modulus = 998244353;
    const auto root = edges.front().first;
    std::vector<std::size_t> index(n, n);
    std::size_t count = 0;
    std::uint64_t orders = 1;
    for (std::size_t v = 0; v < n; ++v) {
        if (out[v] == 0) continue;
        if (v != root) index[v] = count++;
        for (std::size_t k = 2; k < out[v]; ++k) orders = orders * k % modulus;
    }

    // The last exits form an arborescence pointing toward the starting vertex.
    cp::ResidueMatrix minor(count, cp::ResidueMatrix::value_type(count));
    for (const auto& [from, to] : edges) {
        if (from == root || from == to) continue;
        auto& row = minor[index[from]];
        ++row[index[from]];
        if (to != root) {
            auto& cell = row[index[to]];
            cell = cell == 0 ? modulus - 1 : cell - 1;
        }
    }
    std::cout << orders * cp::modular_determinant(std::move(minor), modulus) % modulus << '\n';
}
