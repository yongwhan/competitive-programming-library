// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/eulerian_trail.hpp"
#include "graphs/eulerian_walk.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cases;
    if (!(std::cin >> cases)) {
        return 0;
    }
    const auto print = [](const std::vector<std::size_t>& values) {
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (i != 0) {
                std::cout << ' ';
            }
            std::cout << values[i];
        }
        std::cout << '\n';
    };
    for (std::size_t i = 0; i < cases; ++i) {
        std::size_t vertices, count;
        std::cin >> vertices >> count;
        std::vector<std::pair<std::size_t, std::size_t>> edges(count);
        for (auto& [from, to] : edges) {
            std::cin >> from >> to;
        }
        const auto trail = cp::eulerian_trail(vertices, edges, cp::EulerianKind::undirected);
        if (!trail) {
            std::cout << "No\n";
        } else {
            std::cout << "Yes\n";
            print(trail->vertices);
            print(trail->edges);
        }
    }
}
