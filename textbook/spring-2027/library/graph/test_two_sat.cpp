#include "two_sat.h"

#include <array>
#include <cstdio>
#include <random>
#include <vector>

// Verify against brute force over all 2^n assignments (n <= 8 here, well
// under the n <= 15 brute-force limit). When satisfiable, also check that
// the produced assignment really satisfies every clause.
int main() {
    std::mt19937 rng(4242);
    for (int iter = 0; iter < 2000; ++iter) {
        int n = 1 + (int)(rng() % 8);
        int m = 1 + (int)(rng() % 20);
        TwoSat ts(n);
        std::vector<std::array<int, 4>> clauses;
        for (int i = 0; i < m; ++i) {
            int a = rng() % n, b = rng() % n;
            int na = rng() % 2, nb = rng() % 2;
            ts.addClause(a, na, b, nb);
            clauses.push_back({a, na, b, nb});
        }
        bool sat = ts.solve();

        bool bruteSat = false;
        for (int mask = 0; mask < (1 << n) && !bruteSat; ++mask) {
            bool ok = true;
            for (auto& c : clauses) {
                bool la = (((mask >> c[0]) & 1) ^ c[1]) != 0;
                bool lb = (((mask >> c[2]) & 1) ^ c[3]) != 0;
                if (!la && !lb) {
                    ok = false;
                    break;
                }
            }
            if (ok) bruteSat = true;
        }

        if (sat != bruteSat) {
            std::printf("sat mismatch: iter=%d got=%d want=%d\n", iter, (int)sat, (int)bruteSat);
            return 1;
        }
        if (sat) {
            for (auto& c : clauses) {
                bool la = (ts.values[c[0]] ^ c[1]) != 0;
                bool lb = (ts.values[c[2]] ^ c[3]) != 0;
                if (!la && !lb) {
                    std::printf("returned assignment invalid: iter=%d\n", iter);
                    return 1;
                }
            }
        }
    }
    std::printf("OK\n");
    return 0;
}
