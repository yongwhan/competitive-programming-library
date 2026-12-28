// Stress test for aho_corasick.h: multi-pattern matching vs naive
// per-pattern scanning, including duplicate and nested patterns.
#include "aho_corasick.h"

#include <algorithm>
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
    std::mt19937_64 rng(1618);
    for (int it = 0; it < 1500; it++) {
        int sigma = (int)(rng() % 3) + 1;
        int n = (int)(rng() % 200);
        std::string text;
        for (int i = 0; i < n; i++) text += (char)('a' + rng() % sigma);

        int k = (int)(rng() % 8) + 1;
        std::vector<std::string> pats(k);
        AhoCorasick ac;
        for (int i = 0; i < k; i++) {
            int m = (int)(rng() % 6) + 1;
            for (int j = 0; j < m; j++) pats[i] += (char)('a' + rng() % sigma);
            expect(ac.add(pats[i]) == i, "pattern id sequential");
        }
        ac.build();

        std::vector<std::pair<int, int>> naive;
        for (int i = 0; i < k; i++)
            for (int p = 0; p + (int)pats[i].size() <= n; p++)
                if (text.compare(p, pats[i].size(), pats[i]) == 0) naive.push_back({p, i});
        std::sort(naive.begin(), naive.end());

        auto got = ac.find_all(text);
        std::sort(got.begin(), got.end());
        expect(got == naive, "aho-corasick vs naive per-pattern search");
    }

    // Nested / duplicate patterns edge case
    {
        AhoCorasick ac;
        ac.add("a"); ac.add("aa"); ac.add("aaa"); ac.add("a");
        ac.build();
        auto got = ac.find_all("aaaa");
        // "a" x2 ids at 4 positions, "aa" at 3, "aaa" at 2 => 8 + 3 + 2 = 13
        expect(got.size() == 13, "nested/duplicate pattern count");
    }

    std::printf("OK\n");
    return 0;
}
