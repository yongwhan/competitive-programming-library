// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "trees/rerooting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    std::uint64_t mod;
    if (!(std::cin >> n >> mod)) {
        return 0;
    }
    std::vector<std::pair<std::size_t, std::size_t>> edges(n - 1);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
    }
    const auto answers = cp::reroot_tree<std::uint64_t>(
        n, edges, 1,
        [mod](std::uint64_t a, std::uint64_t b) { return a * b % mod; },
        [](std::size_t, std::uint64_t value) { return value; },
        [mod](std::uint64_t value, std::size_t, std::size_t) { return (value + 1) % mod; });
    for (const auto answer : answers) {
        std::cout << answer << '\n';
    }
}
