// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HEAVY_LIGHT_HPP
#define CP_PRINT_HEAVY_LIGHT_HPP
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;

class HeavyLight {
    using Vertex = std::size_t;
    std::vector<Vertex> parent, depth, size, head, pos, vertex_at_pos;

public:
    struct Segment { Vertex begin, end; bool reversed; };

    HeavyLight(const AdjacencyList& tree, Vertex root)
        : parent(tree.size(), root), depth(tree.size()), size(tree.size(), 1),
          head(tree.size()), pos(tree.size()), vertex_at_pos(tree.size()) {
        Vertex n = tree.size(), timer = 0;
        std::vector<Vertex> order{root}, heavy(n, n);
        for (Vertex i = 0; i < order.size(); ++i) {
            auto v = order[i];
            for (auto u : tree[v]) if (u != parent[v]) {
                parent[u] = v;
                depth[u] = depth[v] + 1;
                order.push_back(u);
            }
        }
        for (auto i = order.size(); i-- > 1;) {
            auto v = order[i], p = parent[v];
            size[p] += size[v];
            if (heavy[p] == n || size[v] > size[heavy[p]]) heavy[p] = v;
        }
        std::vector<Vertex> pending{root};
        while (!pending.empty()) {
            auto first = pending.back();
            pending.pop_back();
            for (auto v = first; v != n; v = heavy[v]) {
                head[v] = first;
                vertex_at_pos[timer] = v;
                pos[v] = timer++;
                for (auto u : tree[v]) if (u != parent[v] && u != heavy[v]) pending.push_back(u);
            }
        }
    }

    Vertex position(Vertex v) const { return pos[v]; }
    Vertex vertex_at(Vertex i) const { return vertex_at_pos[i]; }
    std::pair<Vertex, Vertex> subtree(Vertex v) const { return {pos[v], pos[v]+size[v]}; }

    template<class Visit>
    void for_each_path_segment(Vertex a, Vertex b, bool edges, Visit visit) const {
        std::vector<Segment> suffix;
        while (head[a] != head[b]) {
            if (depth[head[a]] >= depth[head[b]]) {
                visit(Segment{pos[head[a]], pos[a]+1, true});
                a = parent[head[a]];
            } else {
                suffix.push_back({pos[head[b]], pos[b]+1, false});
                b = parent[head[b]];
            }
        }
        if (a == b) {
            if (!edges) visit(Segment{pos[a], pos[a]+1, false});
        } else if (pos[a] > pos[b]) visit(Segment{pos[b]+edges, pos[a]+1, true});
        else visit(Segment{pos[a]+edges, pos[b]+1, false});
        for (auto i = suffix.size(); i-- > 0;) visit(suffix[i]);
    }
};
} // namespace cp
#endif
