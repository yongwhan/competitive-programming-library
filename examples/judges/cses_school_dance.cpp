// SPDX-License-Identifier: MIT
#include <iostream>
#include "graphs/bipartite_right_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, edges;
    if (!(std::cin >> n >> m >> edges)) {
        return 0;
    }
    cp::AdjacencyList pairs(n);
    for (int i = 0; i < edges; ++i) {
        int a, b;
        std::cin >> a >> b;
        pairs[a-1].push_back(b-1);
    }

    const auto [count,mate] = cp::bipartite_right_matching(pairs, m);
    std::cout << count << '\n';
    for (int v = 0; v < m; ++v) {
        if (mate[v] < pairs.size()) {
            std::cout << mate[v]+1 << ' ' << v+1 << '\n';
        }
    }
}
