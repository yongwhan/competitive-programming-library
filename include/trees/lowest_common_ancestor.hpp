// SPDX-License-Identifier: MIT
#ifndef CP_LOWEST_COMMON_ANCESTOR_HPP
#define CP_LOWEST_COMMON_ANCESTOR_HPP

#include "graphs/unweighted_graph.hpp"

#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

class LowestCommonAncestor {
public:
    // Requires a nonempty connected undirected tree with valid vertex indices.
    LowestCommonAncestor(const AdjacencyList& tree, std::size_t root) : depth_(tree.size()) {
        assert(root < tree.size());
        std::vector<std::size_t> parent(tree.size(), tree.size());
        std::vector<std::size_t> ready{root};
        parent[root] = root;
        for (std::size_t i = 0; i < ready.size(); ++i) {
            const auto vertex = ready[i];
            for (const auto to : tree[vertex]) {
                assert(to < tree.size());
                if (parent[to] == tree.size()) {
                    parent[to] = vertex;
                    depth_[to] = depth_[vertex] + 1;
                    ready.push_back(to);
                }
            }
        }
        assert(ready.size() == tree.size());

        up_.push_back(std::move(parent));
        for (auto span = tree.size() / 2; span > 0; span /= 2) {
            const auto& previous = up_.back();
            std::vector<std::size_t> row(tree.size());
            for (std::size_t vertex = 0; vertex < tree.size(); ++vertex) {
                row[vertex] = previous[previous[vertex]];
            }
            up_.push_back(std::move(row));
        }
    }

    std::optional<std::size_t> kth_ancestor(std::size_t vertex, std::size_t steps) const {
        assert(vertex < depth_.size());
        if (steps > depth_[vertex]) {
            return std::nullopt;
        }
        for (std::size_t power = 0; steps > 0; ++power, steps /= 2) {
            if (steps % 2 != 0) {
                vertex = up_[power][vertex];
            }
        }
        return vertex;
    }

    std::size_t lca(std::size_t first, std::size_t second) const {
        assert(first < depth_.size() && second < depth_.size());
        if (depth_[first] < depth_[second]) {
            std::swap(first, second);
        }
        first = *kth_ancestor(first, depth_[first] - depth_[second]);
        if (first == second) {
            return first;
        }
        for (auto level = up_.size(); level-- > 0;) {
            if (up_[level][first] != up_[level][second]) {
                first = up_[level][first];
                second = up_[level][second];
            }
        }
        return up_[0][first];
    }

    std::size_t distance(std::size_t first, std::size_t second) const {
        const auto ancestor = lca(first, second);
        return (depth_[first] - depth_[ancestor]) + (depth_[second] - depth_[ancestor]);
    }

    std::optional<std::size_t> kth_on_path(std::size_t first, std::size_t second,
                                          std::size_t steps) const {
        const auto ancestor = lca(first, second);
        const auto up = depth_[first] - depth_[ancestor];
        if (steps <= up) {
            return kth_ancestor(first, steps);
        }
        const auto down = depth_[second] - depth_[ancestor];
        if (steps - up > down) {
            return std::nullopt;
        }
        return kth_ancestor(second, down - (steps - up));
    }

private:
    std::vector<std::size_t> depth_;
    std::vector<std::vector<std::size_t>> up_;
};

}  // namespace cp
#endif
