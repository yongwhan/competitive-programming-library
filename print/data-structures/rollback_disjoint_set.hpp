// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_ROLLBACK_DISJOINT_SET_HPP
#define CP_PRINT_ROLLBACK_DISJOINT_SET_HPP
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
using std::swap;
using std::size_t;
using std::vector;

class RollbackDisjointSet {
    struct Change { int child, size; };
    vector<int> link;
    vector<Change> history;

public:
    explicit RollbackDisjointSet(size_t n) : link(n,-1) {}
    int find(int v) const {
        while (link[v] >= 0) v = link[v];
        return v;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (link[a] > link[b]) swap(a, b);
        history.push_back({b,link[b]});
        link[a] += link[b];
        link[b] = a;
        return true;
    }

    size_t snapshot() const { return history.size(); }
    size_t components() const { return link.size()-history.size(); }
    size_t component_size(int v) const { return -link[find(v)]; }
    bool connected(int a, int b) const { return find(a) == find(b); }

    void rollback(size_t saved) {
        while (history.size() > saved) {
            auto [b,size] = history.back();
            // There is no path compression, so b still points to the root it joined.
            link[link[b]] -= size;
            link[b] = size;
            history.pop_back();
        }
    }
};
} // namespace cp
#endif
