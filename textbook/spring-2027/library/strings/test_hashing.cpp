// Stress test for hashing.h: substring equality via double hash vs direct
// comparison, both within one string and across two strings.
#include "hashing.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::mt19937_64 rng(864213);
    for (int it = 0; it < 500; it++) {
        int sigma = (int)(rng() % 3) + 1;
        int n = (int)(rng() % 200) + 1;
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % sigma);
        StrHash hs(s);

        for (int q = 0; q < 300; q++) {
            int len = (int)(rng() % n) + 0;
            if (len > n) len = n;
            int l1 = (int)(rng() % (n - len + 1));
            int l2 = (int)(rng() % (n - len + 1));
            bool eq = s.compare(l1, len, s, l2, len) == 0;
            expect(hs.same(l1, l1 + len, l2, l2 + len) == eq,
                   "hash equality vs direct comparison");
            expect((hs.get(l1, l1 + len) == hs.get(l2, l2 + len)) == eq,
                   "get() equality vs direct comparison");
        }

        // cross-string comparison shares process-wide bases
        std::string t;
        int m = (int)(rng() % 200) + 1;
        for (int i = 0; i < m; i++) t += (char)('a' + rng() % sigma);
        StrHash ht(t);
        for (int q = 0; q < 100; q++) {
            int len = (int)(rng() % std::min(n, m)) + 1;
            int l1 = (int)(rng() % (n - len + 1));
            int l2 = (int)(rng() % (m - len + 1));
            bool eq = s.compare(l1, len, t, l2, len) == 0;
            expect((hs.get(l1, l1 + len) == ht.get(l2, l2 + len)) == eq,
                   "cross-string hash equality vs direct comparison");
        }

        // different lengths never compare equal via same()
        if (n >= 2)
            expect(!hs.same(0, n, 0, n - 1), "different lengths not same");
    }
    std::printf("OK\n");
    return 0;
}
