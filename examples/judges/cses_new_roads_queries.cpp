// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/connection_history.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m, q;
    if (!(std::cin >> n >> m >> q)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> roads(m);
    for (auto& [a, b] : roads) {
        std::cin >> a >> b;
        --a;
        --b;
    }
    const cp::ConnectionHistory history(n, roads);
    while (q--) {
        std::size_t a, b;
        std::cin >> a >> b;
        const auto day = history.first_connection(a - 1, b - 1);
        if (day) std::cout << *day << '\n';
        else std::cout << "-1\n";
    }
}
