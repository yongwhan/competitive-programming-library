// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/unweighted_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, edges;
    if (!(std::cin >> vertices >> edges)) {
        return 0;
    }
    cp::AdjacencyList graph(vertices);
    for (std::size_t i = 0; i < edges; ++i) {
        std::size_t first, second;
        std::cin >> first >> second;
        graph[first - 1].push_back(second - 1);
        graph[second - 1].push_back(first - 1);
    }
    const auto distance = cp::breadth_first_distances(graph, 0);
    if (!distance.back()) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    std::vector<std::size_t> route{vertices - 1};
    while (route.back() != 0) {
        const auto vertex = route.back();
        const auto previous = std::find_if(graph[vertex].begin(), graph[vertex].end(), [&](auto to) {
            return distance[to] == *distance[vertex] - 1;
        });
        route.push_back(*previous);
    }
    std::cout << route.size() << '\n';
    for (std::size_t i = route.size(); i > 0; --i) {
        if (i != route.size()) {
            std::cout << ' ';
        }
        std::cout << route[i - 1] + 1;
    }
    std::cout << '\n';
}
