#include "mcmf.h"

#include <array>
#include <cstdio>
#include <random>
#include <vector>

using ll = long long;

// Verify against exhaustive enumeration of all integer edge-flow
// assignments on tiny graphs: among all feasible flows, find the maximum
// value and, among those, the minimum cost.
int main() {
    std::mt19937 rng(86420);
    for (int iter = 0; iter < 300; ++iter) {
        int n = 2 + (int)(rng() % 4);  // 2..5 vertices
        int s = 0, t = n - 1;
        int m = 1 + (int)(rng() % 6);  // 1..6 edges
        MCMF mc(n);
        std::vector<std::array<ll, 4>> edges;  // u, v, cap, cost
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            if (u == v) continue;
            ll cap = rng() % 4, cost = rng() % 5;
            mc.addEdge(u, v, cap, cost);
            edges.push_back({u, v, cap, cost});
        }
        m = (int)edges.size();
        auto [flow, cost] = mc.minCostMaxFlow(s, t);

        ll bestF = 0, bestC = 0;
        std::vector<ll> f(m, 0);
        while (true) {
            // Check flow conservation at internal vertices.
            std::vector<ll> net(n, 0);  // outflow - inflow
            ll c = 0;
            for (int i = 0; i < m; ++i) {
                net[edges[i][0]] += f[i];
                net[edges[i][1]] -= f[i];
                c += f[i] * edges[i][3];
            }
            bool ok = true;
            for (int v = 0; v < n; ++v)
                if (v != s && v != t && net[v] != 0) ok = false;
            if (ok) {
                ll val = net[s];
                if (val > bestF || (val == bestF && c < bestC)) {
                    bestF = val;
                    bestC = c;
                }
            }
            // Next assignment (mixed-radix odometer).
            int i = 0;
            while (i < m) {
                if (f[i] < edges[i][2]) {
                    ++f[i];
                    break;
                }
                f[i] = 0;
                ++i;
            }
            if (i == m) break;
        }

        if (flow != bestF || cost != bestC) {
            std::printf("mismatch: iter=%d n=%d got=(%lld,%lld) want=(%lld,%lld)\n", iter, n, flow,
                        cost, bestF, bestC);
            return 1;
        }
    }
    std::printf("OK\n");
    return 0;
}
