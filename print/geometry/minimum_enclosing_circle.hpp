// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MINIMUM_ENCLOSING_CIRCLE_HPP
#define CP_PRINT_MINIMUM_ENCLOSING_CIRCLE_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <random>
#include <utility>
#include <vector>

namespace cp {
using std::complex;
using std::mt19937;
using std::pair;
using std::shuffle;
using std::sqrt;
using std::vector;

using Z = complex<long double>;

inline auto mec(vector<Z> p, unsigned seed = 0) {
    shuffle(CP_ALL(p), mt19937(seed));
    Z b[3], a, c;
    long double r;
    auto solve = [&](auto self, int n, int k) -> void {
        a = b[0];
        c = k > 1 ? (b[1]-a)/2.L : Z{};
        if (k == 3) {
            Z u = b[1]-a, v = b[2]-a;
            if (auto d = imag(conj(u)*v))
                c = Z(0,1)*(u*norm(v)-v*norm(u))/(2*d);
        }
        r = norm(c);
        if (k < 3)
            CP_FOR(i,n)
                if (norm(p[i]-a-c) > r + r*1e-12L) {
                    b[k] = p[i];
                    self(self,i,k+1);
                }
    };
    solve(solve,p.size(),0);
    return pair{a+c,sqrt(r)};
}
} // namespace cp
#endif
