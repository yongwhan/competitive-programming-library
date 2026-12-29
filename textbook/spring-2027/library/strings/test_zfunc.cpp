// Stress test for zfunc.h: Z-function vs naive longest-common-prefix.
#include "zfunc.h"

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
    std::mt19937_64 rng(999);
    for (int it = 0; it < 4000; it++) {
        int sigma = (int)(rng() % 3) + 1;
        int n = (int)(rng() % 150);
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % sigma);

        auto z = z_function(s);
        expect((int)z.size() == n, "z size");
        for (int i = 0; i < n; i++) {
            int len = 0;
            while (i + len < n && s[len] == s[i + len]) len++;
            expect(z[i] == len, "z_function vs naive");
        }
    }
    expect(z_function("").empty(), "empty string");
    std::printf("OK\n");
    return 0;
}
