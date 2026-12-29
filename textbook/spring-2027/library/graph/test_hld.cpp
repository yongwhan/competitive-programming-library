#include "hld.h"

#include <algorithm>
#include <cstdio>
#include <limits>
#include <random>
#include <vector>

using ll = long long;

// Verify path max and path sum queries (with point updates) against
// brute-force path walks on random trees.
int main() {
    std::mt19937 rng(90210);
    const ll NEG = std::numeric_limits<ll>::min();
    auto opmax = [](ll a, ll b) { return std::max(a, b); };
    auto opsum = [](ll a, ll b) { return a + b; };

    for (int iter = 0; iter < 60; ++iter) {
        int n = 1 + (int)(rng() % 60);
        std::vector<int> par(n, -1);
        HLD<ll, decltype(opmax)> hmax(n, NEG, opmax);
        HLD<ll, decltype(opsum)> hsum(n, 0, opsum);
        for (int v = 1; v < n; ++v) {
            par[v] = rng() % v;
            hmax.addEdge(par[v], v);
            hsum.addEdge(par[v], v);
        }
        std::vector<ll> val(n);
        for (auto& x : val) x = (ll)(rng() % 2001) - 1000;
        hmax.build(0, val);
        hsum.build(0, val);

        std::vector<int> depth(n, 0);
        for (int v = 1; v < n; ++v) depth[v] = depth[par[v]] + 1;

        for (int q = 0; q < 300; ++q) {
            if (rng() % 3 == 0) {
                int v = rng() % n;
                ll x = (ll)(rng() % 2001) - 1000;
                val[v] = x;
                hmax.set(v, x);
                hsum.set(v, x);
            } else {
                int a = rng() % n, b = rng() % n;
                // Brute-force walk a and b up to their LCA, folding values.
                ll wantMax = NEG, wantSum = 0;
                int x = a, y = b;
                while (x != y) {
                    if (depth[x] < depth[y]) std::swap(x, y);
                    wantMax = std::max(wantMax, val[x]);
                    wantSum += val[x];
                    x = par[x];
                }
                wantMax = std::max(wantMax, val[x]);
                wantSum += val[x];
                ll gotMax = hmax.pathQuery(a, b);
                ll gotSum = hsum.pathQuery(a, b);
                if (gotMax != wantMax || gotSum != wantSum) {
                    std::printf("mismatch: iter=%d a=%d b=%d gotMax=%lld wantMax=%lld gotSum=%lld wantSum=%lld\n",
                                iter, a, b, gotMax, wantMax, gotSum, wantSum);
                    return 1;
                }
            }
        }
    }
    std::printf("OK\n");
    return 0;
}
