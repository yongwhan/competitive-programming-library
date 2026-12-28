// SPDX-License-Identifier: MIT
#ifndef CP_HEAVY_PATH_LAYOUT_HPP
#define CP_HEAVY_PATH_LAYOUT_HPP
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
class HeavyPathLayout {
    using V = std::size_t;

protected:
    std::vector<V> parent_, size_, head_, position_, vertex_at_;

public:
    template<class Tree>
    HeavyPathLayout(const Tree& tree, V root)
        : parent_(tree.size(),tree.size()), size_(tree.size(),1),
          head_(tree.size()), position_(tree.size()) {
        auto n = tree.size();
        assert(root < n);
        std::vector<V> order{root}, heavy(n,n);
        parent_[root] = root;
        for (V i = 0; i < order.size(); ++i) {
            auto v = order[i];
            for (auto u : tree[v]) {
                assert(u < n);
                if (parent_[u] != n) continue;
                parent_[u] = v;
                order.push_back(u);
            }
        }
        assert(order.size() == n);
        for (auto i = order.size(); i-- > 1;) {
            auto v = order[i], p = parent_[v];
            size_[p] += size_[v];
            if (heavy[p] == n || size_[heavy[p]] < size_[v]) heavy[p] = v;
        }
        std::vector<V> pending{root};
        vertex_at_.reserve(n);
        while (!pending.empty()) {
            auto h = pending.back();
            pending.pop_back();
            for (auto v = h; v != n; v = heavy[v]) {
                head_[v] = h;
                position_[v] = vertex_at_.size();
                vertex_at_.push_back(v);
                for (auto u : tree[v]) if (u != parent_[v] && u != heavy[v]) pending.push_back(u);
            }
        }
    }

    // The root is its own parent.
    V parent(V v) const { return parent_[v]; }

    V position(V v) const { return position_[v]; }
    V vertex_at(V i) const { return vertex_at_[i]; }

    std::pair<V,V> subtree(V v) const { return {position_[v],position_[v]+size_[v]}; }

    // Visit half-open ranges without imposing an order along the path.
    V lca(V a, V b) const {
        V answer = a;
        // The final range starts at the common ancestor on the shared chain.
        for_each_range(a,b,false,[&](V l, V) { answer = vertex_at(l); });
        return answer;
    }

    template<class Visit>
    void for_each_range(V a, V b, bool edges, Visit visit) const {
        while (head_[a] != head_[b]) {
            if (position_[head_[a]] < position_[head_[b]]) std::swap(a,b);
            visit(position_[head_[a]],position_[a]+1);
            a = parent_[head_[a]];
        }
        auto [l,r] = std::minmax(position_[a],position_[b]);
        if (l+edges <= r) visit(l+edges,r+1);
    }
};
} // namespace cp
#endif
