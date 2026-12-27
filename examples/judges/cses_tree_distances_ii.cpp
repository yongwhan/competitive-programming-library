// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "trees/rerooting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    struct State {
        std::int64_t count, distance;
    };
    std::size_t n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<std::pair<std::size_t, std::size_t>> edges(n - 1);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
    }
    const auto answers = cp::reroot_tree(
        n, edges, State{0, 0},
        [](State a, State b) { return State{a.count + b.count, a.distance + b.distance}; },
        [](std::size_t, State value) { return State{value.count + 1, value.distance}; },
        [](State value, std::size_t, std::size_t) {
            return State{value.count, value.distance + value.count};
        });
    for (std::size_t i = 0; i < n; ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << answers[i].distance;
    }
    std::cout << '\n';
}
