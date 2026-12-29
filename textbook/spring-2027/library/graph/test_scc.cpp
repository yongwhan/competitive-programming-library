#include "scc.h"

#include <algorithm>
#include <cstdio>
#include <random>
#include <utility>
#include <vector>

// Verify against brute-force reachability: u and v share a component iff
// they reach each other; component ids must be reverse-topological.
int main() {
    std::mt19937 rng(777);
    for (int iter = 0; iter < 2000; ++iter) {
        int n = 1 + (int)(rng() % 8);
        int m = (int)(rng() % (n * n + 1));
        SCC scc(n);
        std::vector<std::pair<int, int>> edges;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            scc.addEdge(u, v);
            edges.push_back({u, v});
        }
        scc.run();

        std::vector<std::vector<char>> reach(n, std::vector<char>(n, 0));
        for (int i = 0; i < n; ++i) reach[i][i] = 1;
        for (auto& e : edges) reach[e.first][e.second] = 1;
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (reach[i][k] && reach[k][j]) reach[i][j] = 1;

        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                bool sameComp = scc.comp[u] == scc.comp[v];
                bool mutual = reach[u][v] && reach[v][u];
                if (sameComp != mutual) {
                    std::printf("component mismatch: iter=%d u=%d v=%d\n", iter, u, v);
                    return 1;
                }
            }
        for (auto& e : edges)
            if (scc.comp[e.first] != scc.comp[e.second] && scc.comp[e.first] < scc.comp[e.second]) {
                std::printf("topological order violated: iter=%d edge %d->%d\n", iter, e.first, e.second);
                return 1;
            }
        int maxComp = -1;
        for (int v = 0; v < n; ++v) maxComp = std::max(maxComp, scc.comp[v]);
        if (maxComp + 1 != scc.ncomps) {
            std::printf("ncomps mismatch: iter=%d\n", iter);
            return 1;
        }
    }
    std::printf("OK\n");
    return 0;
}
