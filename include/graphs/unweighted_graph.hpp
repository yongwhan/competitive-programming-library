// SPDX-License-Identifier: MIT
#ifndef CP_UNWEIGHTED_GRAPH_HPP
#define CP_UNWEIGHTED_GRAPH_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

using AdjacencyList = std::vector<std::vector<std::size_t>>;

// A disengaged distance marks an unreachable vertex.
inline std::vector<std::optional<std::size_t>> breadth_first_distances(
    const AdjacencyList& graph, std::size_t source) {
    assert(source < graph.size());
    std::vector<std::optional<std::size_t>> distance(graph.size());
    std::queue<std::size_t> ready;
    distance[source] = 0;
    ready.push(source);
    while (!ready.empty()) {
        const auto vertex = ready.front();
        ready.pop();
        for (const auto to : graph[vertex]) {
            assert(to < graph.size());
            if (!distance[to]) {
                distance[to] = *distance[vertex] + 1;
                ready.push(to);
            }
        }
    }
    return distance;
}

// Returns an empty optional when the directed graph contains a cycle.
inline std::optional<std::vector<std::size_t>> topological_order(const AdjacencyList& graph) {
    const auto count = graph.size();
    std::vector<std::size_t> indegree(count);
    for (const auto& edges : graph) {
        for (const auto to : edges) {
            assert(to < count);
            ++indegree[to];
        }
    }
    std::vector<std::size_t> order;
    order.reserve(count);
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        if (indegree[vertex] == 0) {
            order.push_back(vertex);
        }
    }
    for (std::size_t i = 0; i < order.size(); ++i) {
        for (const auto to : graph[order[i]]) {
            if (--indegree[to] == 0) {
                order.push_back(to);
            }
        }
    }
    if (order.size() != count) {
        return std::nullopt;
    }
    return order;
}

// A cycle anywhere returns nullopt; an unreachable target returns an empty path.
inline std::optional<std::vector<std::size_t>> dag_longest_path(
    const AdjacencyList& graph, std::size_t source, std::size_t target) {
    assert(source < graph.size() && target < graph.size());
    const auto order = topological_order(graph);
    if (!order) {
        return std::nullopt;
    }
    std::vector<std::size_t> length(graph.size());
    std::vector<std::size_t> predecessor(graph.size());
    length[source] = 1;
    for (const auto from : *order) {
        if (length[from] == 0) {
            continue;
        }
        for (const auto to : graph[from]) {
            if (length[to] < length[from] + 1) {
                length[to] = length[from] + 1;
                predecessor[to] = from;
            }
        }
    }
    std::vector<std::size_t> path;
    if (length[target] != 0) {
        path.reserve(length[target]);
        for (auto vertex = target; vertex != source; vertex = predecessor[vertex]) {
            path.push_back(vertex);
        }
        path.push_back(source);
        std::reverse(path.begin(), path.end());
    }
    return path;
}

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
