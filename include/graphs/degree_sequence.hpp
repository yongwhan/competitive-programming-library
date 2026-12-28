// SPDX-License-Identifier: MIT
#ifndef CP_DEGREE_SEQUENCE_HPP
#define CP_DEGREE_SEQUENCE_HPP

#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// Construct a simple undirected graph on 0..n-1 by Havel–Hakimi.
inline std::optional<std::vector<std::pair<int, int>>> realize_degree_sequence(
        const std::vector<int>& degrees) {
    using Entry = std::pair<int, int>;
    std::priority_queue<Entry> remaining;
    const auto size = static_cast<int>(degrees.size());
    for (int vertex = 0; vertex < size; ++vertex) {
        const int degree = degrees[vertex];
        if (degree < 0 || degree >= size) return std::nullopt;
        if (degree != 0) remaining.emplace(degree, vertex);
    }
    std::vector<Entry> edges;
    std::vector<Entry> neighbors;
    while (!remaining.empty()) {
        const auto [degree, vertex] = remaining.top();
        remaining.pop();
        if (static_cast<std::size_t>(degree) > remaining.size()) return std::nullopt;
        neighbors.clear();
        for (int i = 0; i < degree; ++i) {
            const auto [other_degree, other] = remaining.top();
            remaining.pop();
            edges.emplace_back(vertex, other);
            if (other_degree > 1) neighbors.emplace_back(other_degree - 1, other);
        }
        for (const auto& entry : neighbors) remaining.push(entry);
    }
    return edges;
}

}  // namespace cp
#endif
