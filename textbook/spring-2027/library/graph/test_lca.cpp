#include "lca.h"

#include <cstdio>
#include <random>
#include <vector>

// Verify lca/kthAncestor/dist against brute-force parent walks on random trees.
int main() {
    std::mt19937 rng(112233);
    for (int iter = 0; iter < 100; ++iter) {
        int n = 1 + (int)(rng() % 100);
        std::vector<int> par(n, -1);
        LCA lca(n);
        for (int v = 1; v < n; ++v) {
            par[v] = rng() % v;
            lca.addEdge(par[v], v);
        }
        lca.build(0);

        std::vector<int> depth(n, 0);
        for (int v = 1; v < n; ++v) depth[v] = depth[par[v]] + 1;

        auto bruteLca = [&](int a, int b) {
            while (depth[a] > depth[b]) a = par[a];
            while (depth[b] > depth[a]) b = par[b];
            while (a != b) {
                a = par[a];
                b = par[b];
            }
            return a;
        };

        for (int q = 0; q < 300; ++q) {
            int a = rng() % n, b = rng() % n;
            int want = bruteLca(a, b);
            if (lca.lca(a, b) != want) {
                std::printf("lca mismatch: iter=%d a=%d b=%d\n", iter, a, b);
                return 1;
            }
            if (lca.dist(a, b) != depth[a] + depth[b] - 2 * depth[want]) {
                std::printf("dist mismatch: iter=%d a=%d b=%d\n", iter, a, b);
                return 1;
            }
            int k = (int)(rng() % (n + 2));
            int cur = a, left = k;
            while (left > 0 && cur != -1) {
                cur = par[cur];
                --left;
            }
            if (lca.kthAncestor(a, k) != cur) {
                std::printf("kthAncestor mismatch: iter=%d a=%d k=%d\n", iter, a, k);
                return 1;
            }
        }
    }
    std::printf("OK\n");
    return 0;
}
