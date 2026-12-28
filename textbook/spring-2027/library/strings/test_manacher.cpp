// Stress test for manacher.h: odd/even palindrome radii vs brute force.
#include "manacher.h"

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
    std::mt19937_64 rng(112358);
    for (int it = 0; it < 4000; it++) {
        int sigma = (int)(rng() % 3) + 1;
        int n = (int)(rng() % 120);
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % sigma);

        auto [d1, d2] = manacher(s);
        expect((int)d1.size() == n && (int)d2.size() == n, "output sizes");
        for (int i = 0; i < n; i++) {
            int k = 1;  // odd: s[i-k+1..i+k-1] palindrome
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            expect(d1[i] == k, "odd radii vs brute force");

            int e = 0;  // even: s[i-e..i-1] vs s[i..i+e-1]
            while (i - e - 1 >= 0 && i + e < n && s[i - e - 1] == s[i + e]) e++;
            expect(d2[i] == e, "even radii vs brute force");
        }
    }
    std::printf("OK\n");
    return 0;
}
