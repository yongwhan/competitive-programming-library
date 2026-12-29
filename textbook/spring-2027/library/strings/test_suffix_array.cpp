// Stress test for suffix_array.h: suffix array vs naive suffix sort and
// Kasai LCP vs naive pairwise LCP; plus a larger self-consistency run.
#include "suffix_array.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::mt19937_64 rng(2718);
    for (int it = 0; it < 3000; it++) {
        int sigma = (int)(rng() % 4) + 1;
        int n = (int)(rng() % 80);
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % sigma);

        auto sa = suffix_array(s);
        std::vector<int> naive(n);
        std::iota(naive.begin(), naive.end(), 0);
        std::sort(naive.begin(), naive.end(), [&](int a, int b) {
            return s.compare(a, std::string::npos, s, b, std::string::npos) < 0;
        });
        expect(sa == naive, "suffix_array vs naive sort");

        auto lcp = lcp_array(s, sa);
        expect((int)lcp.size() == std::max(0, n - 1), "lcp size");
        for (int i = 0; i + 1 < n; i++) {
            int a = sa[i], b = sa[i + 1], len = 0;
            while (a + len < n && b + len < n && s[a + len] == s[b + len]) len++;
            expect(lcp[i] == len, "kasai lcp vs naive");
        }
    }

    // Larger self-consistency check (order + lcp against direct comparison)
    {
        int n = 100000;
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % 2);
        auto sa = suffix_array(s);
        auto lcp = lcp_array(s, sa);
        std::vector<char> seen(n, 0);
        for (int v : sa) { expect(v >= 0 && v < n && !seen[v], "sa is a permutation"); seen[v] = 1; }
        for (int i = 0; i + 1 < n; i++) {
            int a = sa[i], b = sa[i + 1], k = lcp[i];
            expect(a + k <= n && b + k <= n, "lcp in range");
            expect(s.compare(a, k, s, b, k) == 0, "lcp prefix equal");
            // strict order at position k
            bool ok = (a + k == n) || (b + k < n && s[a + k] < s[b + k]);
            expect(ok, "adjacent suffixes strictly increasing after lcp");
        }
    }

    std::printf("OK\n");
    return 0;
}
