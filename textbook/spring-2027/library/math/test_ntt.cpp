// Stress test for ntt.h: polynomial multiplication vs naive convolution.
#include "ntt.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

static std::vector<long long> naive_multiply(const std::vector<long long>& a,
                                             const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    std::vector<long long> r(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++)
            r[i + j] = (r[i + j] + a[i] % NTT_MOD * (b[j] % NTT_MOD)) % NTT_MOD;
    for (auto& x : r) if (x < 0) x += NTT_MOD;
    return r;
}

int main() {
    std::mt19937_64 rng(424242);

    // Small random sizes, including empty and size-1 inputs
    for (int it = 0; it < 400; it++) {
        int na = (int)(rng() % 80);
        int nb = (int)(rng() % 80);
        std::vector<long long> a(na), b(nb);
        for (auto& x : a) x = (long long)(rng() % (2 * NTT_MOD)) - NTT_MOD;  // include negatives
        for (auto& x : b) x = (long long)(rng() % (2 * NTT_MOD)) - NTT_MOD;
        expect(ntt_multiply(a, b) == naive_multiply(a, b), "ntt vs naive convolution");
    }

    // A couple of larger cases
    for (int it = 0; it < 3; it++) {
        int na = 3000 + (int)(rng() % 1500);
        int nb = 3000 + (int)(rng() % 1500);
        std::vector<long long> a(na), b(nb);
        for (auto& x : a) x = (long long)(rng() % NTT_MOD);
        for (auto& x : b) x = (long long)(rng() % NTT_MOD);
        expect(ntt_multiply(a, b) == naive_multiply(a, b), "ntt vs naive (large)");
    }

    std::printf("OK\n");
    return 0;
}
