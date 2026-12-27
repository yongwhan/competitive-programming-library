// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "graphs/general_weighted_matching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    cp::GeneralWeightedMatching matching(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::int64_t weight;
        std::cin >> u >> v >> weight;
        matching.add_edge(u, v, weight);
    }
    const auto [weight, partner] = matching.solve();
    int count = 0;
    for (int u = 0; u < n; ++u) count += u < partner[u];
    std::cout << count << ' ' << weight << '\n';
    for (int u = 0; u < n; ++u)
        if (u < partner[u]) std::cout << u << ' ' << partner[u] << '\n';
}
