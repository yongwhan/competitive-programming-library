#include "dinic.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>
#include <random>
#include <vector>

using ll = long long;

// Verify max flow against brute-force min cut (max-flow min-cut theorem):
// enumerate every s-t cut on small random graphs.
int main() {
    std::mt19937 rng(31337);
    for (int iter = 0; iter < 1000; ++iter) {
        int n = 2 + (int)(rng() % 6);  // 2..7 vertices
        int s = 0, t = n - 1;
        int m = 1 + (int)(rng() % 12);
        Dinic din(n);
        std::vector<std::array<ll, 3>> edges;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            if (u == v) continue;
            ll c = rng() % 6;
            din.addEdge(u, v, c);
            edges.push_back({u, v, c});
        }
        ll flow = din.maxflow(s, t);
        ll best = std::numeric_limits<ll>::max();
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (!((mask >> s) & 1) || ((mask >> t) & 1)) continue;
            ll cut = 0;
            for (auto& e : edges)
                if (((mask >> e[0]) & 1) && !((mask >> e[1]) & 1)) cut += e[2];
            best = std::min(best, cut);
        }
        if (flow != best) {
            std::printf("mismatch: iter=%d n=%d flow=%lld mincut=%lld\n", iter, n, flow, best);
            return 1;
        }
    }
    std::printf("OK\n");
    return 0;
}
