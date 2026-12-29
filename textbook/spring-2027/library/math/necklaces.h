#pragma once
#include <cassert>
#include <vector>

namespace cplib {

// Rotations of n beads, colors unrestricted. n > 0, colors >= 0, mod > 0.
inline int necklace_count(int n, int colors, int mod) {
    assert(n > 0 && colors >= 0 && mod > 0);
    const long long lifted = 1LL * n * mod;
    std::vector<int> primes;
    int rest = n;
    for (int p = 2; p <= rest / p; ++p) {
        if (rest % p != 0) continue;
        primes.push_back(p);
        do { rest /= p; } while (rest % p == 0);
    }
    if (rest > 1) primes.push_back(rest);

    auto contribution = [&](int cycles) {
        int quotient = n / cycles;
        int phi = quotient;
        for (int p : primes)
            if (quotient % p == 0) phi -= phi / p;
        long long power = colors % lifted, value = 1 % lifted;
        for (int e = cycles; e > 0; e >>= 1) {
            if (e & 1) value = (__int128)value * power % lifted;
            power = (__int128)power * power % lifted;
        }
        return (long long)((__int128)phi * value % lifted);
    };
    long long sum = 0;
    for (int d = 1; d <= n / d; ++d) {
        if (n % d != 0) continue;
        sum = (sum + contribution(d)) % lifted;
        if (d != n / d) sum = (sum + contribution(n / d)) % lifted;
    }
    return (int)(sum / n);
}

}  // namespace cplib
