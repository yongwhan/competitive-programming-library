// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "dynamic-programming/hamiltonian_paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, m;
    if (!(std::cin >> n >> m)) {
        return 0;
    }
    std::vector<std::pair<std::size_t, std::size_t>> edges(m);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u;
        --v;
    }
    std::cout << cp::count_hamiltonian_paths(n, edges, 0, n - 1, 1'000'000'007) << '\n';
}
