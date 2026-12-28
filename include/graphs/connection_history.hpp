// SPDX-License-Identifier: MIT
#ifndef CP_CONNECTION_HISTORY_HPP
#define CP_CONNECTION_HISTORY_HPP

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "trees/lowest_common_ancestor.hpp"

namespace cp {

// First insertion index at which vertices become connected. Insertions are undirected.
class ConnectionHistory {
public:
    ConnectionHistory(std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges)
        : vertices_(vertices), ancestor_(make_tree(vertices, edges), 0) {}

    // Returns 0 for equal vertices, a one-based insertion index, or nullopt.
    std::optional<std::size_t> first_connection(std::size_t a, std::size_t b) const {
        const auto meeting = ancestor_.lca(a + 1, b + 1);
        if (meeting == 0) return std::nullopt;
        return meeting <= vertices_ ? 0 : days_[meeting - vertices_ - 1];
    }

private:
    std::size_t vertices_;
    std::vector<std::size_t> days_;
    LowestCommonAncestor ancestor_;

    AdjacencyList make_tree(std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
        AdjacencyList tree(vertices + 1);
        tree.reserve(2 * vertices + 1);
        DisjointSet components(vertices);
        std::vector<std::size_t> component_root(vertices);
        for (std::size_t i = 0; i < vertices; ++i) component_root[i] = i + 1;
        for (std::size_t i = 0; i < edges.size(); ++i) {
            auto a = components.find(edges[i].first), b = components.find(edges[i].second);
            if (a == b) continue;
            const auto node = tree.size();
            tree.push_back({component_root[a], component_root[b]});
            tree[component_root[a]].push_back(node);
            tree[component_root[b]].push_back(node);
            days_.push_back(i + 1);
            components.unite(a, b);
            component_root[components.find(a)] = node;
        }
        for (std::size_t i = 0; i < vertices; ++i) {
            if (components.find(i) == i) {
                tree[0].push_back(component_root[i]);
                tree[component_root[i]].push_back(0);
            }
        }
        return tree;
    }
};

}  // namespace cp
#endif
