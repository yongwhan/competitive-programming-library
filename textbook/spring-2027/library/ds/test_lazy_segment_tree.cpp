#include "lazy_segment_tree.h"

#include <cstdio>
#include <random>
#include <utility>
#include <vector>

using ll = long long;

int main() {
    std::mt19937 rng(20240719);
    for (int iter = 0; iter < 200; ++iter) {
        int n = 1 + (int)(rng() % 100);
        std::vector<ll> a(n);
        for (auto& x : a) x = (ll)(rng() % 2001) - 1000;
        LazySegmentTree st(a);
        for (int q = 0; q < 300; ++q) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (rng() % 2) {
                ll v = (ll)(rng() % 101) - 50;
                st.update(l, r, v);
                for (int i = l; i < r; ++i) a[i] += v;
            } else {
                ll want = 0;
                for (int i = l; i < r; ++i) want += a[i];
                ll got = st.query(l, r);
                if (got != want) {
                    std::printf("mismatch: n=%d l=%d r=%d got=%lld want=%lld\n", n, l, r, got, want);
                    return 1;
                }
            }
        }
    }
    std::printf("OK\n");
    return 0;
}
