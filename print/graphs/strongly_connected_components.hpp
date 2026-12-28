// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CP_PRINT_STRONGLY_CONNECTED_COMPONENTS_HPP

#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

using AdjacencyList = std::vector<std::vector<std::size_t>>;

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
}  // namespace cp
#endif
