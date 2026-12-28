// SPDX-License-Identifier: MIT
#ifndef CP_SIMPLEX_VALUE_HPP
#define CP_SIMPLEX_VALUE_HPP
#include <cmath>
#include <utility>
#include <valarray>
#include <vector>

namespace cp {
using Ints = std::vector<int>;
using std::abs;
using std::exchange;
using std::swap;
using std::vector;

using Real = long double;
using RealVector = vector<Real>;
using RealMatrix = vector<RealVector>;

// Maximize c*x subject to A*x <= b and x >= 0.
// Return negative infinity for infeasible and positive infinity for unbounded.
inline Real simplex_value(const RealMatrix& a, const RealVector& b,
                          const RealVector& c, RealVector& x, Real eps = 1e-12L) {
    using Row = std::valarray<Real>;
    int m = b.size(), n = c.size();
    vector<Row> t(m+1,Row(n+1));
    Ints basic(m), nonbasic(n);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) t[i][j] = a[i][j];
        basic[i] = n+i;
        t[i][n] = b[i];
    }
    for (int j = 0; j < n; ++j) nonbasic[j] = j;

    auto pivot = [&](int r, int s) {
        auto& row = t[r];
        row *= 1/exchange(row[s],1);
        for (auto& q : t) if (&q != &row && q[s]) q -= row*exchange(q[s],0);
        swap(basic[r],nonbasic[s]);
    };
    auto first = [](const Ints& ids, auto eligible) {
        int best = -1;
        for (int i = 0; i < int(ids.size()); ++i) if (eligible(i) && (best < 0 || ids[i] < ids[best])) best = i;
        return best;
    };

    // Dual simplex with an all-zero objective finds a feasible basis.
    for (;;) {
        int r = first(basic,[&](int i) { return t[i][n] < -eps; });
        if (r < 0) break;
        int s = first(nonbasic,[&](int j) { return t[r][j] < -eps; });
        if (s < 0) return -HUGE_VALL;
        pivot(r,s);
    }
    auto& objective = t[m];
    auto cost = [&](int id) { return id < n ? c[id] : 0; };
    for (int j = 0; j < n; ++j) objective[j] = -cost(nonbasic[j]);
    for (int i = 0; i < m; ++i) objective += t[i]*cost(basic[i]);

    for (;;) {
        int s = first(nonbasic,[&](int j) { return objective[j] < -eps; });
        if (s < 0) break;
        int r = -1;
        Real ratio = 0;
        for (int i = 0; i < m; ++i) if (t[i][s] > eps) {
            auto q = t[i][n]/t[i][s];
            if (r < 0 || q < ratio-eps || (abs(q-ratio) <= eps && basic[i] < basic[r])) {
                r = i;
                ratio = q;
            }
        }
        if (r < 0) return HUGE_VALL;
        pivot(r,s);
    }
    x.assign(n,0);
    for (int i = 0; i < m; ++i) if (basic[i] < n) x[basic[i]] = t[i][n];
    return objective[n];
}
} // namespace cp
#endif
