// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HEAVY_LIGHT_HPP
#define CP_PRINT_HEAVY_LIGHT_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using std::pair;
using std::size_t;
using std::vector;

using AdjacencyList = vector<vector<size_t>>;

class HeavyLight {
    using Vertex = size_t;
    vector<Vertex> parent, size, head, pos, vertex_at_pos;

public:
    struct Segment { Vertex begin, end; bool reversed; };

    HeavyLight(const AdjacencyList& tree, Vertex root)
        : parent(tree.size(), root), size(tree.size(), 1),
          head(tree.size()), pos(tree.size()), vertex_at_pos(tree.size()) {
        Vertex n = tree.size(), timer = 0;
        vector<Vertex> order{root}, heavy(n, n);
        for (Vertex i = 0; i < order.size(); ++i) {
            auto v = order[i];
            for (auto u : tree[v]) if (u != parent[v]) {
                parent[u] = v;
                order.push_back(u);
            }
        }
        for (auto i = order.size(); i-- > 1;) {
            auto v = order[i], p = parent[v];
            size[p] += size[v];
            if (heavy[p] == n || size[v] > size[heavy[p]]) heavy[p] = v;
        }
        vector<Vertex> pending{root};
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
    pair<Vertex, Vertex> subtree(Vertex v) const { return {pos[v], pos[v]+size[v]}; }

    template<class Visit>
    void for_each_path_segment(Vertex a, Vertex b, bool edges, Visit visit) const {
        vector<Segment> suffix;
        while (head[a] != head[b]) {
            // The later head cannot be an ancestor of the earlier head.
            if (pos[head[a]] > pos[head[b]]) {
                visit(Segment{pos[head[a]], pos[a]+1, true});
                a = parent[head[a]];
            } else {
                suffix.push_back({pos[head[b]], pos[b]+1, false});
                b = parent[head[b]];
            }
        }
        auto [lo, hi] = std::minmax(pos[a],pos[b]);
        if (lo+edges <= hi) visit(Segment{lo+edges,hi+1,pos[a] > pos[b]});
        for (auto i = suffix.size(); i-- > 0;) visit(suffix[i]);
    }
};
} // namespace cp
#endif
