#pragma once
#include <utility>
#include <vector>

// Disjoint set union with union by size and path compression.
// Amortized near-O(1) (inverse Ackermann) per operation.
struct DSU {
    std::vector<int> p, sz;
    int comps;

    explicit DSU(int n) : p(n), sz(n, 1), comps(n) {
        for (int i = 0; i < n; ++i) p[i] = i;
    }

    int find(int x) {
        while (p[x] != x) x = p[x] = p[p[x]];  // path halving
        return x;
    }

    bool same(int a, int b) { return find(a) == find(b); }

    int size(int x) { return sz[find(x)]; }

    // Returns true if a and b were in different components.
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        --comps;
        return true;
    }
};
