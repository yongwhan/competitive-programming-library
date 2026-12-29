// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

#include "data-structures/potential_constraints.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<cp::PotentialQuery<std::uint32_t>> queries(q);
    for (auto& [u, v, constraint] : queries) {
        int type;
        std::cin >> type >> u >> v;
        if (type == 0) std::cin >> constraint.emplace();
    }

    constexpr std::uint32_t mod = 998244353;
    const auto add = [](std::uint32_t a, std::uint32_t b) { return (a + b) % mod; };
    const auto negate = [](std::uint32_t a) { return a == 0 ? 0U : mod - a; };
    const auto accept = [](bool valid) { std::cout << valid << '\n'; };
    const auto report = [](std::optional<std::uint32_t> value) {
        if (value) std::cout << *value << '\n';
        else std::cout << "-1\n";
    };
    cp::process_potential_queries(n, queries, std::uint32_t{0}, add, negate, accept, report);
}
