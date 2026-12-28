// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstdint>
#include <iostream>
#include "mathematics/prime_sieve.hpp"
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> frequency(1'000'001);
    int largest = 1;
    for (int i = 0, x; i < n; ++i) {
        std::cin >> x;
        ++frequency[x];
        largest = std::max(largest, x);
    }
    const cp::PrimeSieve sieve(largest);
    std::vector<int> mobius(largest + 1);
    mobius[1] = 1;
    std::int64_t answer = 0;
    for (int d = 1; d <= largest; ++d) {
        if (d > 1) {
            const int p = sieve.smallest_prime_factor(d);
            mobius[d] = (d / p) % p == 0 ? 0 : -mobius[d / p];
        }
        if (mobius[d] == 0) continue;
        std::int64_t count = 0;
        for (int x = d; x <= largest; x += d) count += frequency[x];
        answer += mobius[d] * (count * (count - 1) / 2);
    }
    std::cout << answer << '\n';
}
