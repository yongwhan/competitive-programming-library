// SPDX-License-Identifier: MIT
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/biconnectivity.hpp"

int main() {
    constexpr std::size_t triangles = 100'000;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    edges.reserve(4 * triangles - 1);
    for (std::size_t i = 0; i < triangles; ++i) {
        const auto a = 3 * i;
        edges.emplace_back(a, a + 1);
        edges.emplace_back(a + 1, a + 2);
        edges.emplace_back(a + 2, a);
        if (i > 0) {
            edges.emplace_back(a - 1, a);
        }
    }
    const auto start = std::chrono::steady_clock::now();
    const auto decomposition = cp::biconnectivity(3 * triangles, edges);
    const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
    const auto bridges = std::count(decomposition.bridge.begin(), decomposition.bridge.end(), true);
    const auto cuts = std::count(decomposition.articulation.begin(), decomposition.articulation.end(), true);
    std::cout << edges.size() << " edges, " << decomposition.vertex_blocks.size() << " blocks, "
              << bridges << " bridges, " << elapsed.count() << " ms\n";
    return bridges == triangles - 1 && cuts == 2 * (triangles - 1) &&
                   decomposition.vertex_blocks.size() == 2 * triangles - 1 &&
                   decomposition.edge_components.size() == triangles ? 0 : 1;
}
