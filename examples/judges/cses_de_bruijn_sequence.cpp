// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "graphs/eulerian_walk.hpp"

int main() {
    std::size_t length;
    if (!(std::cin >> length)) return 0;
    const auto states = std::size_t{1} << (length - 1);
    cp::EulerAdjacency graph(states);
    for (std::size_t state = 0; state < states; ++state) {
        for (std::size_t bit = 0; bit < 2; ++bit) {
            const auto edge = 2 * state + bit;
            graph[state].emplace_back(edge % states, edge);
        }
    }
    const auto tour = cp::eulerian_walk(graph, 2 * states, 0);
    std::string result(length - 1, '0');
    result.reserve(tour->edges.size() + length - 1);
    for (const auto edge : tour->edges) result.push_back(edge % 2 == 0 ? '0' : '1');
    std::cout << result << '\n';
}
