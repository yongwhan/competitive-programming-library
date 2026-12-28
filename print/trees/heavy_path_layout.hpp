// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HEAVY_PATH_LAYOUT_HPP
#define CP_PRINT_HEAVY_PATH_LAYOUT_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::minmax;
using std::pair;
using std::size_t;
using std::swap;

class HeavyPathLayout {
    using V = size_t;

protected:
    Indices parent_, size_, head_, position_, vertex_at_;

public:
    template<class Tree>
    HeavyPathLayout(const Tree& tree, V root)
        : parent_(tree.size()), size_(tree.size()+1,1),
          head_(tree.size()), position_(tree.size()) {
        auto n = tree.size();
        size_[n] = 0;
        Indices order{root}, heavy(n,n);
        parent_[root] = root;
        CP_FOR(i,order.size()) {
            auto v = order[i];
            for (auto u : tree[v]) if (u != parent_[v]) {
                parent_[u] = v;
                order.push_back(u);
            }
        }
        for (auto i = n; --i;) {
            auto v = order[i], p = parent_[v];
            size_[p] += size_[v];
            if (size_[heavy[p]] < size_[v]) heavy[p] = v;
        }
        order = {root};
        while (!order.empty()) {
            auto h = order.back();
            order.pop_back();
            for (auto v = h; v != n; v = heavy[v]) {
                head_[v] = h;
                position_[v] = vertex_at_.size();
                vertex_at_.push_back(v);
                for (auto u : tree[v]) if (u != parent_[v] && u != heavy[v]) order.push_back(u);
            }
        }
    }

    V position(V v) const { return position_[v]; }
    V vertex_at(V i) const { return vertex_at_[i]; }
    pair<V,V> subtree(V v) const { return {position_[v],position_[v]+size_[v]}; }

    V lca(V a, V b) const {
        V answer = a;
        // The final range starts at the common ancestor on the shared chain.
        for_each_range(a,b,false,[&](V l, V) { answer = vertex_at(l); });
        return answer;
    }

    template<class Visit>
    void for_each_range(V a, V b, bool edges, Visit visit) const {
        while (head_[a] != head_[b]) {
            if (position_[head_[a]] < position_[head_[b]]) swap(a,b);
            visit(position_[head_[a]],position_[a]+1);
            a = parent_[head_[a]];
        }
        auto [l,r] = minmax(position_[a],position_[b]);
        if (l+edges <= r) visit(l+edges,r+1);
    }
};
} // namespace cp
#endif
