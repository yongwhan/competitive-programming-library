// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_ROLLBACK_DISJOINT_SET_HPP
#define CP_PRINT_ROLLBACK_DISJOINT_SET_HPP
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
using std::size_t;
using std::vector;

class RollbackDisjointSet {
    struct Change { int a, b, old_a, old_b; };
    vector<int> link;
    vector<Change> history;
    size_t groups;

public:
    explicit RollbackDisjointSet(size_t n) : link(n, -1), groups(n) {}
    int find(int v) const {
        while (link[v] >= 0) v = link[v];
        return v;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (link[a] > link[b]) std::swap(a, b);
        history.push_back({a, b, link[a], link[b]});
        link[a] += link[b];
        link[b] = a;
        --groups;
        return true;
    }

    size_t snapshot() const { return history.size(); }
    size_t components() const { return groups; }
    size_t component_size(int v) const { return -link[find(v)]; }
    bool connected(int a, int b) const { return find(a) == find(b); }

    void rollback(size_t saved) {
        while (history.size() > saved) {
            auto [a, b, old_a, old_b] = history.back();
            link[a] = old_a;
            link[b] = old_b;
            history.pop_back();
            ++groups;
        }
    }
};
} // namespace cp
#endif
