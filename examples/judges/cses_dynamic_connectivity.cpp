// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>
#include <utility>

#include "graphs/offline_dynamic_connectivity.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, initial, events;
    if (!(std::cin >> vertices >> initial >> events)) {
        return 0;
    }
    cp::OfflineDynamicConnectivity connectivity(vertices, events + 1);
    using Edge = std::pair<std::size_t, std::size_t>;
    std::map<Edge, std::size_t> opened_at;
    const auto read_edge = []() -> Edge {
        std::size_t a, b;
        std::cin >> a >> b;
        return {std::min(a, b) - 1, std::max(a, b) - 1};
    };
    for (std::size_t i = 0; i < initial; ++i) {
        opened_at.emplace(read_edge(), 0);
    }
    for (std::size_t time = 1; time <= events; ++time) {
        int type;
        std::cin >> type;
        const auto edge = read_edge();
        if (type == 1) {
            opened_at.emplace(edge, time);
        } else {
            const auto start = opened_at.find(edge);
            connectivity.add_edge(start->second, time, edge.first, edge.second);
            opened_at.erase(start);
        }
    }
    for (const auto& [edge, begin] : opened_at) {
        connectivity.add_edge(begin, events + 1, edge.first, edge.second);
    }
    connectivity.run([](std::size_t time, const auto& sets) {
        if (time != 0) {
            std::cout << ' ';
        }
        std::cout << sets.components();
    });
    std::cout << '\n';
}
