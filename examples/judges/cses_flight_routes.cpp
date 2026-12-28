// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include "graphs/shortest_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t cities, flights, routes;
    if (!(std::cin >> cities >> flights >> routes)) return 0;
    std::vector<std::vector<cp::WeightedEdge>> graph(cities);
    for (std::size_t i = 0; i < flights; ++i) {
        std::size_t from, to;
        std::uint64_t cost;
        std::cin >> from >> to >> cost;
        graph[from - 1].push_back({to - 1, cost});
    }

    using State = std::pair<std::uint64_t, std::size_t>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> next;
    std::vector<std::size_t> accepted(cities);
    next.emplace(0, 0);
    while (!next.empty()) {
        const auto [price, city] = next.top();
        next.pop();
        if (accepted[city] == routes) continue;
        ++accepted[city];
        if (city + 1 == cities) {
            std::cout << price << (accepted[city] == routes ? '\n' : ' ');
            if (accepted[city] == routes) break;
        }
        for (const auto edge : graph[city]) {
            if (accepted[edge.to] < routes) {
                next.emplace(price + edge.weight, edge.to);
            }
        }
    }
}
