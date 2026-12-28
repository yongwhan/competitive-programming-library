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

#include "graphs/strongly_connected_components.hpp"

namespace cp {

// visit_edges(u, emit) calls emit(v) for each outgoing edge.
template<class VisitEdges>
std::vector<std::optional<std::size_t>> multi_source_breadth_first_distances(
    std::size_t vertices, const std::vector<std::size_t>& sources, VisitEdges visit_edges) {
    std::vector<std::optional<std::size_t>> distance(vertices);
    std::queue<std::size_t> ready;
    for (const auto source : sources) {
        assert(source < vertices);
        if (!distance[source]) {
            distance[source] = 0;
            ready.push(source);
        }
    }
    while (!ready.empty()) {
        const auto vertex = ready.front();
        ready.pop();
        visit_edges(vertex, [&](std::size_t to) {
            assert(to < vertices);
            if (!distance[to]) {
                distance[to] = *distance[vertex] + 1;
                ready.push(to);
            }
        });
    }
    return distance;
}

inline std::vector<std::optional<std::size_t>> multi_source_breadth_first_distances(
    const AdjacencyList& graph, const std::vector<std::size_t>& sources) {
    return multi_source_breadth_first_distances(graph.size(), sources, [&](auto vertex, auto emit) {
        for (const auto to : graph[vertex]) {
            emit(to);
        }
    });
}

// A disengaged distance marks an unreachable vertex.
inline std::vector<std::optional<std::size_t>> breadth_first_distances(
    const AdjacencyList& graph, std::size_t source) {
    return multi_source_breadth_first_distances(graph, {source});
}

// Returns a simple cycle with the first vertex repeated, or an empty vector.
// For an undirected graph, supply symmetric adjacency without parallel edges.
inline std::vector<std::size_t> find_graph_cycle(const AdjacencyList& graph, bool directed) {
    enum class State { unseen, active, complete };
    std::vector<State> state(graph.size(), State::unseen);
    std::vector<std::size_t> parent(graph.size(), graph.size());
    std::vector<std::pair<std::size_t, std::size_t>> search;
    for (std::size_t root = 0; root < graph.size(); ++root) {
        if (state[root] != State::unseen) {
            continue;
        }
        state[root] = State::active;
        search.emplace_back(root, 0);
        while (!search.empty()) {
            auto& [vertex, edge] = search.back();
            if (edge == graph[vertex].size()) {
                state[vertex] = State::complete;
                search.pop_back();
                continue;
            }
            const auto to = graph[vertex][edge++];
            assert(to < graph.size());
            if (!directed && to == parent[vertex]) {
                continue;
            }
            if (state[to] == State::active) {
                std::vector<std::size_t> cycle{to};
                for (auto v = vertex; v != to; v = parent[v]) {
                    cycle.push_back(v);
                }
                cycle.push_back(to);
                std::reverse(cycle.begin(), cycle.end());
                return cycle;
            }
            if (state[to] == State::unseen) {
                parent[to] = vertex;
                state[to] = State::active;
                search.emplace_back(to, 0);
            }
        }
    }
    return {};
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

}  // namespace cp
#endif
