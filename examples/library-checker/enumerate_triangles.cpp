// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/advanced_unweighted.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::uint32_t> weights(n);
    for (auto& weight : weights) std::cin >> weight;
    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    constexpr std::uint32_t mod = 998244353;
    std::uint64_t sum = 0;
    cp::for_each_triangle(graph, [&](auto u, auto v, auto w) {
        sum = (sum + std::uint64_t{weights[u]} * weights[v] % mod * weights[w]) % mod;
    });
    std::cout << sum << '\n';
}
