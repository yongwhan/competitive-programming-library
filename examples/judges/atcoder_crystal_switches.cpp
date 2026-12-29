// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/zero_one_bfs.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, roads, switches;
    if (!(std::cin >> count >> roads >> switches)) return 0;
    // Layer 0 contains roads that start open.
    std::vector<std::vector<std::size_t>> adjacent(2 * count);
    while (roads--) {
        std::size_t a, b;
        int open;
        std::cin >> a >> b >> open;
        const auto layer = open == 1 ? 0 : count;
        a = a - 1 + layer;
        b = b - 1 + layer;
        adjacent[a].push_back(b);
        adjacent[b].push_back(a);
    }
    std::vector<bool> can_switch(count);
    while (switches--) {
        std::size_t vertex;
        std::cin >> vertex;
        can_switch[vertex - 1] = true;
    }

    const auto distance = cp::zero_one_bfs(2 * count, 0, [&](std::size_t state, auto emit) {
        for (const auto neighbor : adjacent[state]) emit(neighbor, 1);
        if (can_switch[state % count]) emit((state + count) % (2 * count), 0);
    });
    const auto best = std::min(distance[count - 1], distance[2 * count - 1]);
    if (best == cp::zero_one_unreachable) std::cout << -1 << '\n';
    else std::cout << best << '\n';
}
