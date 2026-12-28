#include "segment_tree.h"

#include <algorithm>
#include <cstdio>
#include <random>
#include <utility>
#include <vector>

using ll = long long;

int main() {
    std::mt19937 rng(12345);

    // Part 1: range min with point assignment (commutative op).
    const ll INF = 1000000000000000000LL;
    auto opmin = [](ll x, ll y) { return std::min(x, y); };
    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + (int)(rng() % 40);
        std::vector<ll> a(n);
        for (auto& x : a) x = (ll)(rng() % 2001) - 1000;
        SegmentTree<ll, decltype(opmin)> st(a, INF, opmin);
        for (int q = 0; q < 100; ++q) {
            if (rng() % 2) {
                int i = rng() % n;
                ll v = (ll)(rng() % 2001) - 1000;
                a[i] = v;
                st.set(i, v);
            } else {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) std::swap(l, r);
                ll want = INF;
                for (int i = l; i < r; ++i) want = std::min(want, a[i]);
                ll got = st.query(l, r);
                if (got != want) {
                    std::printf("min mismatch: n=%d l=%d r=%d got=%lld want=%lld\n", n, l, r, got, want);
                    return 1;
                }
            }
        }
    }

    // Part 2: non-commutative op — composition of affine maps x -> a*x + b (mod p).
    const ll MOD = 1000000007LL;
    struct Aff {
        ll a, b;
        bool operator==(const Aff& o) const { return a == o.a && b == o.b; }
    };
    auto comp = [](const Aff& f, const Aff& g) {  // apply f first, then g
        return Aff{g.a * f.a % MOD, (g.a * f.b + g.b) % MOD};
    };
    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + (int)(rng() % 30);
        std::vector<Aff> a(n);
        for (auto& f : a) f = Aff{1 + (ll)(rng() % 100), (ll)(rng() % 100)};
        SegmentTree<Aff, decltype(comp)> st(a, Aff{1, 0}, comp);
        for (int q = 0; q < 60; ++q) {
            if (rng() % 2) {
                int i = rng() % n;
                Aff f{1 + (ll)(rng() % 100), (ll)(rng() % 100)};
                a[i] = f;
                st.set(i, f);
            } else {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) std::swap(l, r);
                Aff want{1, 0};
                for (int i = l; i < r; ++i) want = comp(want, a[i]);
                Aff got = st.query(l, r);
                if (!(got == want)) {
                    std::printf("affine mismatch: n=%d l=%d r=%d\n", n, l, r);
                    return 1;
                }
            }
        }
    }

    std::printf("OK\n");
    return 0;
}
