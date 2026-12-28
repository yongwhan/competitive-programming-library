#pragma once
#include <algorithm>
#include <vector>

// Lowest common ancestor via binary lifting.
// Build O(n log n) (iterative BFS, safe on deep trees), queries O(log n).
struct LCA {
    int n, LOG;
    std::vector<std::vector<int>> g, up;
    std::vector<int> depth;

    explicit LCA(int n_) : n(n_), g(n_) {
        LOG = 1;
        while ((1 << LOG) < std::max(n, 2)) ++LOG;
    }

    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void build(int root = 0) {
        up.assign(LOG, std::vector<int>(n, root));
        depth.assign(n, 0);
        std::vector<int> order;
        order.reserve(n);
        std::vector<char> seen(n, 0);
        order.push_back(root);
        seen[root] = 1;
        for (int i = 0; i < (int)order.size(); ++i) {
            int u = order[i];
            for (int v : g[u])
                if (!seen[v]) {
                    seen[v] = 1;
                    depth[v] = depth[u] + 1;
                    up[0][v] = u;
                    order.push_back(v);
                }
        }
        for (int k = 1; k < LOG; ++k)
            for (int v = 0; v < n; ++v) up[k][v] = up[k - 1][up[k - 1][v]];
    }

    // k-th ancestor of v (0th = v itself); -1 if k > depth[v].
    int kthAncestor(int v, int k) const {
        if (k > depth[v]) return -1;
        for (int i = 0; i < LOG; ++i)
            if ((k >> i) & 1) v = up[i][v];
        return v;
    }

    int lca(int a, int b) const {
        if (depth[a] < depth[b]) std::swap(a, b);
        int d = depth[a] - depth[b];
        for (int i = 0; i < LOG; ++i)
            if ((d >> i) & 1) a = up[i][a];
        if (a == b) return a;
        for (int i = LOG - 1; i >= 0; --i)
            if (up[i][a] != up[i][b]) {
                a = up[i][a];
                b = up[i][b];
            }
        return up[0][a];
    }

    int dist(int a, int b) const { return depth[a] + depth[b] - 2 * depth[lca(a, b)]; }
};
