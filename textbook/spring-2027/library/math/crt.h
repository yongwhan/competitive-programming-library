#pragma once
// Chinese remainder theorem: pairwise coprime and general (non-coprime) case.
// C++17, header-only, no I/O.
#include <cstddef>
#include <utility>
#include <vector>

#include "modops.h"

namespace cplib {

// Solve x = r1 (mod m1), x = r2 (mod m2); m1, m2 >= 1, need not be coprime.
// Returns {x, l} with l = lcm(m1, m2) and 0 <= x < l, or {-1, 0} if no
// solution. Caller must ensure lcm fits in a signed 64-bit integer.
inline std::pair<i64, i64> crt(i64 r1, i64 m1, i64 r2, i64 m2) {
    r1 %= m1; if (r1 < 0) r1 += m1;
    r2 %= m2; if (r2 < 0) r2 += m2;
    auto [g, p, q] = extgcd(m1, m2);
    (void)q;
    if ((r2 - r1) % g != 0) return {-1, 0};
    i64 md = m2 / g;                 // modulus for the Bezout coefficient
    i64 l = m1 / g * m2;             // lcm
    i64 t = (i64)((__int128)(((r2 - r1) / g) % md) * (p % md) % md);
    if (t < 0) t += md;
    return {r1 + m1 * t, l};
}

// Solve the whole system x = r[i] (mod m[i]). Same return convention.
inline std::pair<i64, i64> crt(const std::vector<i64>& r, const std::vector<i64>& m) {
    i64 R = 0, M = 1;
    for (size_t i = 0; i < r.size(); i++) {
        auto res = crt(R, M, r[i], m[i]);
        if (res.second == 0) return {-1, 0};
        R = res.first;
        M = res.second;
    }
    return {R, M};
}

}  // namespace cplib
