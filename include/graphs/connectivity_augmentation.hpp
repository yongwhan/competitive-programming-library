// SPDX-License-Identifier: MIT
#ifndef CP_CONNECTIVITY_AUGMENTATION_HPP
#define CP_CONNECTIVITY_AUGMENTATION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "graphs/strongly_connected_components.hpp"

namespace cp {

// Minimum edge augmentation of an undirected tree with at least three vertices.
inline std::vector<std::pair<std::size_t, std::size_t>> bridge_free_tree_augmentation(
        const AdjacencyList& tree) {
    const auto n = tree.size();
    assert(n >= 3);
    std::size_t root = 0;
    while (tree[root].size() == 1) ++root;
    std::vector<std::size_t> leaves;
    std::vector<std::pair<std::size_t, std::size_t>> stack{{root, n}};
    while (!stack.empty()) {
        const auto [v, parent] = stack.back();
        stack.pop_back();
        if (tree[v].size() == 1) leaves.push_back(v);
        for (auto to : tree[v]) if (to != parent) stack.emplace_back(to, v);
    }
    const auto half = leaves.size() / 2;
    std::vector<std::pair<std::size_t, std::size_t>> edges;
    for (std::size_t i = 0; i < (leaves.size() + 1) / 2; ++i) {
        edges.emplace_back(leaves[i], leaves[i + half]);
    }
    return edges;
}

// Add the minimum number of arcs needed to make a directed graph strongly connected.
inline std::vector<std::pair<std::size_t, std::size_t>> strongly_connected_augmentation(
        const AdjacencyList& graph) {
    const auto scc = strongly_connected_components(graph);
    const auto n = scc.count;
    if (n <= 1) return {};
    AdjacencyList dag(n);
    std::vector<std::size_t> representatives(n);
    std::vector<bool> incoming(n), marked(n), paired_sink(n);
    for (std::size_t from = 0; from < graph.size(); ++from) {
        const auto a = scc.component[from];
        representatives[a] = from;
        for (auto to : graph[from]) {
            const auto b = scc.component[to];
            if (a == b) continue;
            dag[a].push_back(b);
            incoming[b] = true;
        }
    }
    std::vector<std::pair<std::size_t, std::size_t>> pairs, stack;
    std::vector<std::size_t> unused_sources, unused_sinks;
    for (std::size_t source = 0; source < n; ++source) {
        if (incoming[source]) continue;
        marked[source] = true;
        stack.emplace_back(source, 0);
        auto sink = n;
        while (!stack.empty()) {
            auto& [v, edge] = stack.back();
            if (dag[v].empty()) {
                sink = v;
                stack.clear();
                break;
            }
            if (edge == dag[v].size()) {
                stack.pop_back();
                continue;
            }
            const auto to = dag[v][edge++];
            if (!marked[to]) {
                marked[to] = true;
                stack.emplace_back(to, 0);
            }
        }
        if (sink == n) unused_sources.push_back(source);
        else {
            paired_sink[sink] = true;
            pairs.emplace_back(source, sink);
        }
    }
    for (std::size_t v = 0; v < n; ++v) {
        if (dag[v].empty() && !paired_sink[v]) unused_sinks.push_back(v);
    }
    assert(!pairs.empty());
    std::vector<std::pair<std::size_t, std::size_t>> answer;
    const auto connect = [&](std::size_t from, std::size_t to) {
        answer.emplace_back(representatives[from], representatives[to]);
    };
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        connect(pairs[i].second, pairs[(i + 1) % pairs.size()].first);
    }
    for (std::size_t i = 0; i < std::max(unused_sources.size(), unused_sinks.size()); ++i) {
        const auto from = i < unused_sinks.size() ? unused_sinks[i] : pairs[0].second;
        const auto to = i < unused_sources.size() ? unused_sources[i] : pairs[0].first;
        connect(from, to);
    }
    return answer;
}

}  // namespace cp
#endif
