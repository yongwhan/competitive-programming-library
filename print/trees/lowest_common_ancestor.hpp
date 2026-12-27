// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LOWEST_COMMON_ANCESTOR_HPP
#define CP_PRINT_LOWEST_COMMON_ANCESTOR_HPP
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>
#include "graphs/unweighted_graph.hpp"

namespace cp {
class LowestCommonAncestor {
    using Vertex = std::size_t;
    std::vector<Vertex> depth;
    std::vector<std::vector<Vertex>> up;

public:
    LowestCommonAncestor(const AdjacencyList& tree, Vertex root)
        : depth(tree.size()), up(1, std::vector<Vertex>(tree.size(), root)) {
        std::vector<Vertex> order{root};
        for (Vertex i = 0; i < order.size(); ++i) {
            auto v = order[i];
            for (auto u : tree[v]) if (u != up[0][v]) {
                up[0][u] = v;
                depth[u] = depth[v] + 1;
                order.push_back(u);
            }
        }
        for (auto size = tree.size(); size > 1; size /= 2) {
            const auto& row = up.back();
            std::vector<Vertex> next(tree.size());
            for (Vertex v = 0; v < next.size(); ++v) next[v] = row[row[v]];
            up.push_back(std::move(next));
        }
    }

    std::optional<Vertex> kth_ancestor(Vertex v, Vertex k) const {
        if (k > depth[v]) return std::nullopt;
        for (Vertex i = 0; k; ++i, k >>= 1) if (k & 1) v = up[i][v];
        return v;
    }

    Vertex lca(Vertex a, Vertex b) const {
        if (depth[a] < depth[b]) std::swap(a, b);
        a = *kth_ancestor(a, depth[a]-depth[b]);
        if (a == b) return a;
        for (auto i = up.size(); i-- > 0;) if (up[i][a] != up[i][b]) {
            a = up[i][a];
            b = up[i][b];
        }
        return up[0][a];
    }

    Vertex distance(Vertex a, Vertex b) const { return depth[a]+depth[b]-2*depth[lca(a,b)]; }

    std::optional<Vertex> kth_on_path(Vertex a, Vertex b, Vertex k) const {
        auto c = lca(a, b), left = depth[a]-depth[c], right = depth[b]-depth[c];
        if (k <= left) return kth_ancestor(a, k);
        if (k-left > right) return std::nullopt;
        return kth_ancestor(b, right-(k-left));
    }
};
} // namespace cp
#endif
