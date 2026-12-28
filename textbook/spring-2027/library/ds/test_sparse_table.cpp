#include "sparse_table.h"

#include <algorithm>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>

using ll = long long;

int main() {
    std::mt19937 rng(2718);
    auto opmin = [](ll x, ll y) { return std::min(x, y); };
    auto opmax = [](ll x, ll y) { return std::max(x, y); };
    auto opgcd = [](ll x, ll y) { return std::gcd(x, y); };

    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + (int)(rng() % 80);
        std::vector<ll> a(n);
        for (auto& x : a) x = (ll)(rng() % 1000) + 1;
        SparseTable<ll, decltype(opmin)> smin(a, opmin);
        SparseTable<ll, decltype(opmax)> smax(a, opmax);
        SparseTable<ll, decltype(opgcd)> sgcd(a, opgcd);
        for (int l = 0; l < n; ++l) {
            ll mn = a[l], mx = a[l], g = a[l];
            for (int r = l + 1; r <= n; ++r) {
                mn = std::min(mn, a[r - 1]);
                mx = std::max(mx, a[r - 1]);
                g = std::gcd(g, a[r - 1]);
                if (smin.query(l, r) != mn || smax.query(l, r) != mx || sgcd.query(l, r) != g) {
                    std::printf("mismatch: n=%d l=%d r=%d\n", n, l, r);
                    return 1;
                }
            }
        }
    }
    std::printf("OK\n");
    return 0;
}
