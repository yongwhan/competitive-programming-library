#include "fenwick.h"

#include <cstdio>
#include <random>
#include <utility>
#include <vector>

using ll = long long;

int main() {
    std::mt19937 rng(555);

    // Part 1: point add / prefix and range sums with arbitrary (also negative) values.
    for (int iter = 0; iter < 200; ++iter) {
        int n = 1 + (int)(rng() % 60);
        Fenwick<ll> fw(n);
        std::vector<ll> a(n, 0);
        for (int q = 0; q < 200; ++q) {
            if (rng() % 2) {
                int i = rng() % n;
                ll v = (ll)(rng() % 2001) - 1000;
                fw.add(i, v);
                a[i] += v;
            } else {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) std::swap(l, r);
                ll want = 0;
                for (int i = l; i < r; ++i) want += a[i];
                if (fw.sum(l, r) != want) {
                    std::printf("sum mismatch: n=%d l=%d r=%d\n", n, l, r);
                    return 1;
                }
            }
        }
    }

    // Part 2: kth order statistic over nonnegative counts.
    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + (int)(rng() % 40);
        Fenwick<ll> fw(n);
        std::vector<ll> c(n, 0);
        int adds = (int)(rng() % 80);
        for (int q = 0; q < adds; ++q) {
            int i = rng() % n;
            ll v = rng() % 4;
            fw.add(i, v);
            c[i] += v;
        }
        ll total = 0;
        for (ll x : c) total += x;
        for (ll k = 1; k <= total + 2; ++k) {
            int want = n;
            ll run = 0;
            for (int i = 0; i < n; ++i) {
                run += c[i];
                if (run >= k) { want = i; break; }
            }
            int got = fw.kth(k);
            if (got != want) {
                std::printf("kth mismatch: n=%d k=%lld got=%d want=%d\n", n, k, got, want);
                return 1;
            }
        }
    }

    std::printf("OK\n");
    return 0;
}
