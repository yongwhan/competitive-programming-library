#pragma once
#include <array>
#include <cassert>
#include <vector>
namespace course_ref {
inline int square_subset_count(const std::vector<int>& values,
                               int mod = 1000000007) {
    assert(mod > 0);
    constexpr std::array<int, 19> primes{
        2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67
    };
    constexpr int dimensions = (int)primes.size();
    std::array<int, dimensions> pivot{};
    int free = 0;
    for (int x : values) {
        assert(1 <= x && x <= 70);
        int mask = 0;
        for (int b = 0; b < dimensions; ++b)
            while (x % primes[b] == 0) {
                mask ^= 1 << b;
                x /= primes[b];
            }
        for (int b = dimensions - 1; b >= 0; --b) {
            if (!(mask >> b & 1)) continue;
            if (pivot[b] == 0) {
                pivot[b] = mask;
                break;
            }
            mask ^= pivot[b];
        }
        free += mask == 0;
    }
    long long ways = 1 % mod, power = 2 % mod;
    for (; free > 0; free >>= 1) {
        if (free & 1) ways = ways * power % mod;
        power = power * power % mod;
    }
    return (int)((ways + mod - 1) % mod);
}
}  // namespace course_ref
