// SPDX-License-Identifier: MIT
#ifndef CP_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CP_STRONGLY_CONNECTED_COMPONENTS_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

using AdjacencyList = std::vector<std::vector<std::size_t>>;

struct StrongComponents {
    std::size_t count;
    // Component IDs increase along each directed edge between distinct components.
    std::vector<std::size_t> component;
};

inline StrongComponents strongly_connected_components(const AdjacencyList& graph) {
    const auto count = graph.size();
    AdjacencyList reverse(count);
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        for (const auto to : graph[vertex]) {
            assert(to < count);
            reverse[to].push_back(vertex);
        }
    }

    std::vector<bool> seen(count);
    std::vector<std::size_t> finish;
    finish.reserve(count);
    std::vector<std::pair<std::size_t, std::size_t>> search;
    for (std::size_t start = 0; start < count; ++start) {
        if (seen[start]) {
            continue;
        }
        seen[start] = true;
        search.emplace_back(start, 0);
        while (!search.empty()) {
            auto& [vertex, edge] = search.back();
            if (edge == graph[vertex].size()) {
                finish.push_back(vertex);
                search.pop_back();
                continue;
            }
            const auto to = graph[vertex][edge++];
            if (!seen[to]) {
                seen[to] = true;
                search.emplace_back(to, 0);
            }
        }
    }

    StrongComponents result{0, std::vector<std::size_t>(count, count)};
    std::vector<std::size_t> pending;
    for (auto it = finish.rbegin(); it != finish.rend(); ++it) {
        if (result.component[*it] != count) {
            continue;
        }
        const auto id = result.count++;
        result.component[*it] = id;
        pending.push_back(*it);
        while (!pending.empty()) {
            const auto vertex = pending.back();
            pending.pop_back();
            for (const auto to : reverse[vertex]) {
                if (result.component[to] == count) {
                    result.component[to] = id;
                    pending.push_back(to);
                }
            }
        }
    }
    return result;
}

}  // namespace cp
#endif
