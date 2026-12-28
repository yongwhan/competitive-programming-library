#pragma once
#include <algorithm>
#include <utility>
#include <vector>

#include "../ds/segment_tree.h"

// Heavy-light decomposition over vertex values, with a segment tree
// underneath: point update O(log n), path fold O(log^2 n).
// Op must be associative AND commutative (path pieces are combined out of
// order); `id` is its identity. Fully iterative -- safe on deep trees.
// Usage: addEdge all tree edges, then build(root, values), then set/pathQuery.
template <class T, class Op>
struct HLD {
    int n, timer = 0;
    std::vector<std::vector<int>> g;
    std::vector<int> par, depth, heavy, head, pos, sz;
    T id;
    Op op;
    SegmentTree<T, Op> tree;

    HLD(int n_, T id_, Op op_)
        : n(n_), g(n_), par(n_, -1), depth(n_, 0), heavy(n_, -1), head(n_, 0), pos(n_, 0),
          sz(n_, 1), id(id_), op(op_), tree(n_, id_, op_) {}

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void build(int root, const std::vector<T>& vals) {
        // BFS order (children after parents).
        std::vector<int> order;
        order.reserve(n);
        order.push_back(root);
        par[root] = -1;
        for (int i = 0; i < (int)order.size(); ++i) {
            int u = order[i];
            for (int v : g[u])
                if (v != par[u]) {
                    par[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push_back(v);
                }
        }
        // Subtree sizes and heavy children, processing children first.
        for (int i = n - 1; i > 0; --i) {
            int u = order[i], p = par[u];
            sz[p] += sz[u];
            if (heavy[p] == -1 || sz[u] > sz[heavy[p]]) heavy[p] = u;
        }
        // Decompose into chains; each chain gets contiguous positions.
        std::vector<int> stk = {root};
        while (!stk.empty()) {
            int h = stk.back();
            stk.pop_back();
            for (int u = h; u != -1; u = heavy[u]) {
                head[u] = h;
                pos[u] = timer++;
                for (int v : g[u])
                    if (v != par[u] && v != heavy[u]) stk.push_back(v);
            }
        }
        for (int v = 0; v < n; ++v) tree.set(pos[v], vals[v]);
    }

    // value at vertex v := val
    void set(int v, const T& val) { tree.set(pos[v], val); }

    // Fold over all vertex values on the a-b path (inclusive).
    T pathQuery(int a, int b) const {
        T res = id;
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) std::swap(a, b);
            res = op(res, tree.query(pos[head[a]], pos[a] + 1));
            a = par[head[a]];
        }
        if (depth[a] > depth[b]) std::swap(a, b);
        res = op(res, tree.query(pos[a], pos[b] + 1));
        return res;
    }
};
