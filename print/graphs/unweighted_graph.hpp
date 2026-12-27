// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_UNWEIGHTED_GRAPH_HPP
#define CP_PRINT_UNWEIGHTED_GRAPH_HPP
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;

inline std::vector<std::optional<std::size_t>> breadth_first_distances(
    const AdjacencyList& graph, std::size_t source) {
    std::vector<std::optional<std::size_t>> distance(graph.size());
    std::vector<std::size_t> queue{source};
    distance[source] = 0;
    for (std::size_t i = 0; i < queue.size(); ++i) {
        for (auto v : graph[queue[i]]) if (!distance[v]) {
            distance[v] = *distance[queue[i]] + 1;
            queue.push_back(v);
        }
    }
    return distance;
}

inline std::optional<std::vector<std::size_t>> topological_order(const AdjacencyList& graph) {
    std::vector<std::size_t> incoming(graph.size()), order;
    for (const auto& edges : graph) for (auto v : edges) ++incoming[v];
    for (std::size_t v = 0; v < graph.size(); ++v) if (!incoming[v]) order.push_back(v);
    for (std::size_t i = 0; i < order.size(); ++i) {
        for (auto v : graph[order[i]]) if (!--incoming[v]) order.push_back(v);
    }
    if (order.size() != graph.size()) return std::nullopt;
    return order;
}

struct StrongComponents {
    std::size_t count;
    std::vector<std::size_t> component;
};

// Iterative Kosaraju. Component IDs are in topological order.
inline StrongComponents strongly_connected_components(const AdjacencyList& graph) {
    auto n = graph.size();
    AdjacencyList reverse(n);
    std::vector<std::size_t> cursor(n), finish, stack, id(n, n);
    std::vector<bool> seen(n);
    for (std::size_t v = 0; v < n; ++v) for (auto u : graph[v]) reverse[u].push_back(v);
    for (std::size_t start = 0; start < n; ++start) if (!seen[start]) {
        seen[start] = true;
        stack.push_back(start);
        while (!stack.empty()) {
            auto v = stack.back();
            if (cursor[v] == graph[v].size()) {
                finish.push_back(v);
                stack.pop_back();
            } else {
                auto u = graph[v][cursor[v]++];
                if (!seen[u]) { seen[u] = true; stack.push_back(u); }
            }
        }
    }
    std::size_t count = 0;
    for (auto i = finish.size(); i-- > 0;) if (id[finish[i]] == n) {
        id[finish[i]] = count;
        stack.push_back(finish[i]);
        while (!stack.empty()) {
            auto v = stack.back();
            stack.pop_back();
            for (auto u : reverse[v]) if (id[u] == n) {
                id[u] = count;
                stack.push_back(u);
            }
        }
        ++count;
    }
    return {count, std::move(id)};
}
} // namespace cp
#endif
