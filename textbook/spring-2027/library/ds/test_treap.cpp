#include "treap.h"

#include <algorithm>
#include <cstdio>
#include <random>
#include <utility>
#include <vector>

using ll = long long;

int main() {
    std::mt19937 rng(13579);
    for (int iter = 0; iter < 30; ++iter) {
        Treap t;
        std::vector<ll> v;
        for (int q = 0; q < 3000; ++q) {
            int choice = rng() % 4;
            if (choice == 0 || v.empty()) {
                int pos = rng() % (v.size() + 1);
                ll val = (ll)(rng() % 100000);
                t.insert(pos, val);
                v.insert(v.begin() + pos, val);
            } else if (choice == 1) {
                int pos = rng() % v.size();
                t.erase(pos);
                v.erase(v.begin() + pos);
            } else if (choice == 2) {
                int l = rng() % (v.size() + 1), r = rng() % (v.size() + 1);
                if (l > r) std::swap(l, r);
                t.reverse(l, r);
                std::reverse(v.begin() + l, v.begin() + r);
            } else {
                int pos = rng() % v.size();
                if (t.get(pos) != v[pos]) {
                    std::printf("get mismatch at q=%d pos=%d\n", q, pos);
                    return 1;
                }
            }
            if (t.size() != (int)v.size()) {
                std::printf("size mismatch at q=%d: got=%d want=%d\n", q, t.size(), (int)v.size());
                return 1;
            }
            if (q % 100 == 99) {
                for (int i = 0; i < (int)v.size(); ++i)
                    if (t.get(i) != v[i]) {
                        std::printf("full-compare mismatch at q=%d i=%d\n", q, i);
                        return 1;
                    }
            }
        }
        for (int i = 0; i < (int)v.size(); ++i)
            if (t.get(i) != v[i]) {
                std::printf("final mismatch at i=%d\n", i);
                return 1;
            }
    }
    std::printf("OK\n");
    return 0;
}
