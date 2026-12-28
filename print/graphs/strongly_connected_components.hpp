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
    for (std::size_t v = 0; v < n; ++v) for (auto u : graph[v]) reverse[u].push_back(v);
    auto push = [&](std::size_t v) {
        // Cursor zero means unseen. On the stack, cursor-1 is the next edge.
        if (!cursor[v]) { cursor[v] = 1; stack.push_back(v); }
    };
    for (std::size_t s = 0; s < n; ++s) {
        push(s);
        while (!stack.empty()) {
            auto v = stack.back();
            auto& i = cursor[v];
            if (i <= graph[v].size()) {
                auto u = graph[v][i-1];
                ++i;
                push(u);
            } else {
                finish.push_back(v);
                stack.pop_back();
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
