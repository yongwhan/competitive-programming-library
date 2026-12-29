// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/disjoint_set.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::pair<std::size_t,std::size_t>> bridges(m);
    for (auto& [a,b] : bridges) {
        std::cin >> a >> b;
        --a;
        --b;
    }

    cp::DisjointSet sets(n);
    std::uint64_t disconnected = std::uint64_t(n)*(n-1)/2;
    std::vector<std::uint64_t> answers(m);
    for (auto i = m; i--;) {
        answers[i] = disconnected;
        const auto [a,b] = bridges[i];
        if (sets.connected(a,b)) continue;
        disconnected -= std::uint64_t(sets.component_size(a))*sets.component_size(b);
        sets.unite(a,b);
    }
    for (auto answer : answers) std::cout << answer << '\n';
}
