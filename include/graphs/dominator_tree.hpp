// SPDX-License-Identifier: MIT
#ifndef CP_DOMINATOR_TREE_HPP
#define CP_DOMINATOR_TREE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {

// Immediate dominators from source. The root dominates itself and unreachable
// vertices have no parent. Uses the simple Lengauer–Tarjan algorithm.
inline std::vector<std::optional<std::size_t>> dominator_tree(
    const AdjacencyList& graph, std::size_t source) {
    const auto count = graph.size();
    assert(source < count);
    // Work in DFS preorder, reserving index 0 for an absent vertex.
    std::vector<std::size_t> number(count), vertex{count, source}, parent{0, 0};
    std::vector<std::pair<std::size_t, std::size_t>> stack{{source, 0}};
    number[source] = 1;
    while (!stack.empty()) {
        auto& [from, next] = stack.back();
        if (next == graph[from].size()) {
            stack.pop_back();
            continue;
        }
        const auto to = graph[from][next++];
        assert(to < count);
        if (number[to] == 0) {
            number[to] = vertex.size();
            vertex.push_back(to);
            parent.push_back(number[from]);
            stack.emplace_back(to, 0);
        }
    }

    const auto reached = vertex.size();
    std::vector<std::vector<std::size_t>> predecessors(reached), bucket(reached);
    for (std::size_t v = 1; v < reached; ++v) {
        for (const auto to : graph[vertex[v]]) {
            predecessors[number[to]].push_back(v);
        }
    }

    std::vector<std::size_t> semi(reached), label(reached), ancestor(reached), immediate(reached);
    std::iota(semi.begin(), semi.end(), std::size_t{0});
    std::iota(label.begin(), label.end(), std::size_t{0});
    std::vector<std::size_t> path;
    const auto eval = [&](std::size_t v) {
        path.clear();
        for (auto x = v; ancestor[ancestor[x]] != 0; x = ancestor[x]) {
            path.push_back(x);
        }
        for (auto it = path.rbegin(); it != path.rend(); ++it) {
            const auto x = *it;
            const auto p = ancestor[x];
            if (semi[label[p]] < semi[label[x]]) {
                label[x] = label[p];
            }
            ancestor[x] = ancestor[p];
        }
        return label[v];
    };

    for (std::size_t w = reached - 1; w > 1; --w) {
        for (const auto v : predecessors[w]) {
            semi[w] = std::min(semi[w], semi[eval(v)]);
        }
        bucket[semi[w]].push_back(w);
        const auto p = parent[w];
        ancestor[w] = p;
        for (const auto v : bucket[p]) {
            const auto best = eval(v);
            immediate[v] = semi[best] < semi[v] ? best : p;
        }
        bucket[p].clear();
    }

    std::vector<std::optional<std::size_t>> result(count);
    result[source] = source;
    for (std::size_t w = 2; w < reached; ++w) {
        if (immediate[w] != semi[w]) {
            immediate[w] = immediate[immediate[w]];
        }
        result[vertex[w]] = vertex[immediate[w]];
    }
    return result;
}

}  // namespace cp
#endif
