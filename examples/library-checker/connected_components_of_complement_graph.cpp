// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "graphs/strongly_connected_components.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    cp::AdjacencyList graph(n);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    const auto pivot = static_cast<std::size_t>(std::min_element(
        graph.begin(), graph.end(), [](const auto& a, const auto& b) {
            return a.size() < b.size();
        }) - graph.begin());
    const auto& neighbors = graph[pivot];
    std::vector<bool> is_neighbor(n);
    for (const auto v : neighbors) is_neighbor[v] = true;
    cp::DisjointSet components(n);
    for (std::size_t v = 0; v < n; ++v) {
        if (!is_neighbor[v]) components.unite(pivot, v);
    }

    // Only the neighbors of the minimum-degree pivot can lie in other components.
    // Their pairwise scan is O(m), since degree(pivot)^2 <= n * degree(pivot) <= 2m.
    const auto outside = n - neighbors.size();
    std::vector<std::size_t> seen(n, n);
    for (std::size_t i = 0; i < neighbors.size(); ++i) {
        const auto v = neighbors[i];
        std::size_t edges_to_outside = 0;
        for (const auto to : graph[v]) {
            if (!is_neighbor[to]) ++edges_to_outside;
            seen[to] = v;
        }
        if (edges_to_outside < outside) components.unite(pivot, v);
        for (std::size_t j = 0; j < i; ++j) {
            if (seen[neighbors[j]] != v) components.unite(v, neighbors[j]);
        }
    }

    std::vector<std::size_t> group(n, n);
    std::vector<std::vector<std::size_t>> output;
    for (std::size_t v = 0; v < n; ++v) {
        auto& index = group[components.find(v)];
        if (index == n) {
            index = output.size();
            output.emplace_back();
        }
        output[index].push_back(v);
    }
    std::cout << output.size() << '\n';
    for (const auto& component : output) {
        std::cout << component.size();
        for (const auto v : component) std::cout << ' ' << v;
        std::cout << '\n';
    }
}
