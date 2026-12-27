// SPDX-License-Identifier: MIT
#ifndef CP_REROOTING_HPP
#define CP_REROOTING_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

// Compute one tree-DP value per root. Neighbor order is edge insertion order.
template<class Value, class Merge, class Finish, class Lift>
std::vector<Value> reroot_tree(
    std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges,
    const Value& identity, Merge merge, Finish finish, Lift lift) {
    if (vertices == 0) {
        assert(edges.empty());
        return {};
    }
    assert(edges.size() == vertices - 1);
    struct Adjacent {
        std::size_t to, incoming;
    };
    std::vector<std::vector<Adjacent>> graph(vertices);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto [u, v] = edges[i];
        assert(u < vertices && v < vertices);
        graph[u].push_back({v, 2 * i});
        graph[v].push_back({u, 2 * i + 1});
    }

    const auto no_arc = edges.size() * 2;
    std::vector<std::size_t> parent(vertices, vertices), parent_arc(vertices, no_arc), order{0};
    order.reserve(vertices);
    parent[0] = 0;
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto u = order[i];
        for (const auto& [v, arc] : graph[u]) {
            if (parent[v] == vertices) {
                parent[v] = u;
                parent_arc[v] = arc ^ 1;
                order.push_back(v);
            }
        }
    }
    assert(order.size() == vertices);

    std::vector<Value> incoming(edges.size() * 2, identity);
    for (auto i = order.size(); i-- > 1;) {
        const auto u = order[i];
        auto total = identity;
        for (const auto& neighbor : graph[u]) {
            if (neighbor.incoming != parent_arc[u]) {
                total = merge(total, incoming[neighbor.incoming]);
            }
        }
        incoming[parent_arc[u] ^ 1] = lift(finish(u, total), u, parent[u]);
    }

    std::vector<Value> answer(vertices, identity);
    std::vector<Value> prefix;
    for (const auto u : order) {
        const auto& neighbors = graph[u];
        prefix.assign(neighbors.size() + 1, identity);
        for (std::size_t i = 0; i < neighbors.size(); ++i) {
            prefix[i + 1] = merge(prefix[i], incoming[neighbors[i].incoming]);
        }
        answer[u] = finish(u, prefix.back());
        auto suffix = identity;
        for (auto i = neighbors.size(); i-- > 0;) {
            const auto& [v, arc] = neighbors[i];
            if (arc != parent_arc[u]) {
                incoming[arc ^ 1] = lift(finish(u, merge(prefix[i], suffix)), u, v);
            }
            suffix = merge(incoming[arc], suffix);
        }
    }
    return answer;
}

}  // namespace cp
#endif
