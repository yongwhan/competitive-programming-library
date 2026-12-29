// Stress test for kmp.h: prefix function and matching vs naive.
#include "kmp.h"

#include <cstdio>
#include <cstdlib>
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
    std::mt19937_64 rng(555);
    for (int it = 0; it < 3000; it++) {
        int sigma = (int)(rng() % 3) + 1;
        int n = (int)(rng() % 120);
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % sigma);

        // prefix function vs naive
        auto pi = prefix_function(s);
        for (int i = 0; i < n; i++) {
            int best = 0;
            for (int len = 1; len <= i; len++)
                if (s.compare(0, len, s, i - len + 1, len) == 0) best = len;
            expect(pi[i] == best, "prefix_function vs naive");
        }

        // matching vs naive
        int m = (int)(rng() % 6) + 1;
        std::string pat;
        for (int i = 0; i < m; i++) pat += (char)('a' + rng() % sigma);
        std::vector<int> naive;
        for (int i = 0; i + m <= n; i++)
            if (s.compare(i, m, pat) == 0) naive.push_back(i);
        expect(kmp_find(s, pat) == naive, "kmp_find vs naive");
    }

    // edge cases
    expect(kmp_find("", "a").empty(), "empty text");
    expect(kmp_find("abc", "").empty(), "empty pattern");
    expect(kmp_find("aaaa", "aa") == std::vector<int>({0, 1, 2}), "overlapping matches");

    std::printf("OK\n");
    return 0;
}
