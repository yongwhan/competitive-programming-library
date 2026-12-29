// SPDX-License-Identifier: MIT
#ifndef CP_ADVANCED_UNWEIGHTED_HPP
#define CP_ADVANCED_UNWEIGHTED_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {

// Emit each triangle once in a simple undirected graph.
template<class Emit>
void for_each_triangle(const AdjacencyList& graph, Emit emit) {
    const auto n = graph.size();
    AdjacencyList forward(n);
    for (std::size_t u = 0; u < n; ++u) {
        for (const auto v : graph[u]) {
            if (std::pair{graph[u].size(), u} < std::pair{graph[v].size(), v}) {
                forward[u].push_back(v);
            }
        }
    }

    std::vector<std::size_t> seen(n, n);
    for (std::size_t u = 0; u < n; ++u) {
        for (const auto w : forward[u]) seen[w] = u;
        for (const auto v : forward[u]) {
            for (const auto w : forward[v]) {
                if (seen[w] == u) emit(u, v, w);
            }
        }
    }
}

// For each vertex, find the distance to the nearest marked vertex other than itself.
inline std::vector<int> distances_to_other_sources(
        const AdjacencyList& graph, const std::vector<std::size_t>& sources) {
    struct Label { std::size_t vertex, source; int distance; };
    const auto n = graph.size();
    std::vector<std::array<std::size_t, 2>> labels(n, {n, n});
    std::vector<Label> queue;
    std::vector<int> answer(n, -1);
    const auto enqueue = [&](std::size_t vertex, std::size_t source, int distance) {
        auto& found = labels[vertex];
        if (found[0] == source || found[1] == source || found[1] != n) return;
        found[found[0] == n ? 0 : 1] = source;
        if (vertex != source && answer[vertex] == -1) answer[vertex] = distance;
        queue.push_back({vertex, source, distance});
    };
    for (auto source : sources) enqueue(source, source, 0);
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const auto [v, source, distance] = queue[i];
        for (auto to : graph[v]) enqueue(to, source, distance + 1);
    }
    return answer;
}

// Minimize the vector of positions of vertices 0, 1, ..., n-1 in a topological order.
inline std::optional<std::vector<std::size_t>> earliest_vertex_topological_order(
        const AdjacencyList& graph) {
    const auto n = graph.size();
    AdjacencyList reverse(n);
    std::vector<std::size_t> degree(n), order;
    std::priority_queue<std::size_t> leaves;
    for (std::size_t v = 0; v < n; ++v) {
        degree[v] = graph[v].size();
        if (degree[v] == 0) leaves.push(v);
        for (auto to : graph[v]) reverse[to].push_back(v);
    }
    while (!leaves.empty()) {
        auto v = leaves.top();
        leaves.pop();
        order.push_back(v);
        for (auto from : reverse[v]) if (--degree[from] == 0) leaves.push(from);
    }
    if (order.size() != n) return std::nullopt;
    std::reverse(order.begin(), order.end());
    return order;
}

// Shortest cycle in a simple undirected graph, or -1 for a forest.
inline int undirected_girth(const AdjacencyList& graph) {
    const auto n = graph.size();
    int best = std::numeric_limits<int>::max();
    std::vector<int> distance(n);
    std::vector<std::size_t> parent(n), queue(n);
    for (std::size_t root = 0; root < n && best > 3; ++root) {
        std::fill(distance.begin(), distance.end(), -1);
        distance[root] = 0;
        parent[root] = n;
        queue[0] = root;
        std::size_t end = 1;
        for (std::size_t i = 0; i < end; ++i) {
            const auto v = queue[i];
            if (2 * distance[v] >= best) break;
            for (auto to : graph[v]) {
                if (distance[to] < 0) {
                    distance[to] = distance[v] + 1;
                    parent[to] = v;
                    queue[end++] = to;
                } else if (to != parent[v] && parent[to] != v) {
                    best = std::min(best, distance[v] + distance[to] + 1);
                }
            }
        }
    }
    return best == std::numeric_limits<int>::max() ? -1 : best;
}

struct LengthWalkQuery {
    std::size_t from, to;
    int length;
};

// Offline exact-length walks in an undirected graph with nonnegative lengths.
inline std::vector<bool> exact_length_walks(
        const AdjacencyList& graph, const std::vector<LengthWalkQuery>& queries) {
    const auto n = graph.size();
    std::vector<std::vector<std::size_t>> grouped(n);
    for (std::size_t i = 0; i < queries.size(); ++i) grouped[queries[i].from].push_back(i);
    std::vector<bool> answer(queries.size());
    std::vector<int> distance(2 * n);
    std::vector<std::size_t> queue(2 * n);
    for (std::size_t from = 0; from < n; ++from) {
        if (grouped[from].empty()) continue;
        std::fill(distance.begin(), distance.end(), -1);
        queue[0] = 2 * from;
        distance[2 * from] = 0;
        std::size_t end = 1;
        for (std::size_t i = 0; i < end; ++i) {
            const auto state = queue[i];
            for (auto to : graph[state / 2]) {
                const auto next = 2 * to + ((state & 1) ^ 1);
                if (distance[next] >= 0) continue;
                distance[next] = distance[state] + 1;
                queue[end++] = next;
            }
        }
        for (auto i : grouped[from]) {
            const auto& query = queries[i];
            const auto best = distance[2 * query.to + (query.length & 1)];
            answer[i] = best >= 0 && best <= query.length
                && (query.length == 0 || !graph[from].empty());
        }
    }
    return answer;
}

// Cover a directed acyclic graph by at most two disjoint directed paths.
inline std::optional<std::array<std::vector<std::size_t>, 2>> split_into_two_dag_paths(
        const AdjacencyList& graph) {
    const auto n = graph.size();
    const auto order = topological_order(graph);
    if (!order) return std::nullopt;
    std::array<std::vector<std::size_t>, 2> answer;
    if (n == 0) return answer;
    // Use one-based topological positions and reserve zero for the empty path.
    std::vector<std::size_t> position(n);
    for (std::size_t i = 0; i < n; ++i) position[(*order)[i]] = i + 1;
    AdjacencyList incoming(n + 1);
    for (std::size_t from = 0; from < n; ++from) {
        for (auto to : graph[from]) incoming[position[to]].push_back(position[from]);
    }
    const auto missing = n + 1;
    std::vector<std::size_t> generation(n + 1, missing), previous(n + 1, missing);
    std::size_t current_generation = 0, other = 0;
    generation[0] = 0;
    for (std::size_t i = 2; i <= n; ++i) {
        bool retain = false;
        auto switch_from = generation[0] == current_generation ? std::size_t{0} : missing;
        for (auto from : incoming[i]) {
            if (from == i - 1) retain = true;
            else if (generation[from] == current_generation) switch_from = from;
        }
        if (!retain && switch_from == missing) return std::nullopt;
        if (!retain) ++current_generation;
        if (switch_from != missing) {
            other = i - 1;
            generation[other] = current_generation;
            previous[other] = switch_from;
        }
    }
    std::size_t active = 0;
    for (std::size_t i = n; i != 0; --i) {
        answer[active].push_back((*order)[i - 1]);
        if (other != 0 && other == i - 1) {
            other = previous[other];
            active ^= 1;
        }
    }
    for (auto& path : answer) std::reverse(path.begin(), path.end());
    return answer;
}

}  // namespace cp
#endif
