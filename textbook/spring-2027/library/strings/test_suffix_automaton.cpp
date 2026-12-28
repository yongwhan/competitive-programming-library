// Stress test for suffix_automaton.h: distinct substring count and
// occurrence counts vs brute force on short random strings.
#include "suffix_automaton.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <set>
#include <string>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

static long long naive_count(const std::string& s, const std::string& p) {
    if (p.empty() || p.size() > s.size()) return 0;
    long long c = 0;
    for (size_t i = 0; i + p.size() <= s.size(); i++)
        if (s.compare(i, p.size(), p) == 0) c++;
    return c;
}

int main() {
    std::mt19937_64 rng(1234321);
    for (int it = 0; it < 800; it++) {
        int sigma = (int)(rng() % 3) + 1;
        int n = (int)(rng() % 40) + 1;
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % sigma);

        SuffixAutomaton sam(s);

        // distinct substrings vs brute-force set
        std::set<std::string> subs;
        for (int i = 0; i < n; i++)
            for (int len = 1; i + len <= n; len++) subs.insert(s.substr(i, len));
        expect(sam.distinct_substrings() == (long long)subs.size(),
               "distinct substrings vs brute force");

        // occurrence counts: every actual substring + random probe strings
        for (const auto& p : subs)
            expect(sam.count_occurrences(p) == naive_count(s, p),
                   "occurrence count vs naive (real substrings)");
        for (int q = 0; q < 30; q++) {
            int m = (int)(rng() % 6) + 1;
            std::string p;
            for (int j = 0; j < m; j++) p += (char)('a' + rng() % (sigma + 1));
            expect(sam.count_occurrences(p) == naive_count(s, p),
                   "occurrence count vs naive (random probes)");
        }
    }

    // single character / uniform string edge cases
    {
        SuffixAutomaton sam(std::string("aaaaa"));
        expect(sam.distinct_substrings() == 5, "aaaaa distinct");
        expect(sam.count_occurrences("aa") == 4, "aaaaa count aa");
        expect(sam.count_occurrences("b") == 0, "absent char");
    }

    std::printf("OK\n");
    return 0;
}
