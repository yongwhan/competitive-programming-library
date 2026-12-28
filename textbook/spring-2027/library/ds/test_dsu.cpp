#include "dsu.h"

#include <cstdio>
#include <random>
#include <vector>

int main() {
    std::mt19937 rng(999);
    for (int iter = 0; iter < 300; ++iter) {
        int n = 1 + (int)(rng() % 50);
        DSU d(n);
        std::vector<int> label(n);
        for (int i = 0; i < n; ++i) label[i] = i;
        for (int q = 0; q < 200; ++q) {
            int a = rng() % n, b = rng() % n;
            if (rng() % 2) {
                bool merged = d.unite(a, b);
                bool bruteMerged = label[a] != label[b];
                if (merged != bruteMerged) {
                    std::printf("unite mismatch: n=%d a=%d b=%d\n", n, a, b);
                    return 1;
                }
                if (bruteMerged) {
                    int old = label[b], nw = label[a];
                    for (int i = 0; i < n; ++i)
                        if (label[i] == old) label[i] = nw;
                }
            } else {
                if (d.same(a, b) != (label[a] == label[b])) {
                    std::printf("same mismatch: n=%d a=%d b=%d\n", n, a, b);
                    return 1;
                }
                int szA = 0;
                for (int i = 0; i < n; ++i)
                    if (label[i] == label[a]) ++szA;
                if (d.size(a) != szA) {
                    std::printf("size mismatch: n=%d a=%d\n", n, a);
                    return 1;
                }
            }
        }
        int comps = 0;
        for (int i = 0; i < n; ++i) {
            bool first = true;
            for (int j = 0; j < i; ++j)
                if (label[j] == label[i]) first = false;
            if (first) ++comps;
        }
        if (comps != d.comps) {
            std::printf("comps mismatch: got=%d want=%d\n", d.comps, comps);
            return 1;
        }
    }
    std::printf("OK\n");
    return 0;
}
