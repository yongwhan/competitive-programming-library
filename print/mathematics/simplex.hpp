// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SIMPLEX_HPP
#define CP_PRINT_SIMPLEX_HPP
#include "../notation.hpp"
#include <cmath>
#include <utility>
#include <valarray>
#include <vector>

namespace cp {
using Ints = std::vector<int>;
using std::abs;
using std::swap;
using std::vector;

using Real = long double;
using RealVector = vector<Real>;
using RealMatrix = vector<RealVector>;

enum class LinearProgramStatus { optimal, infeasible, unbounded };
struct LinearProgramResult {
    LinearProgramStatus status;
    Real value = 0;
    RealVector x{};
};

// Maximize c*x subject to A*x <= b and x >= 0.
inline LinearProgramResult simplex(const RealMatrix& a, const RealVector& b,
                                   const RealVector& c, Real eps = 1e-12L) {
    using Status = LinearProgramStatus;
    using Row = std::valarray<Real>;
    int m = b.size(), n = c.size();
    vector<Row> t(m+1,Row(n+1));
    Ints basic(m), nonbasic(n);
    CP_FOR(i,m) {
        CP_FOR(j,n) t[i][j] = a[i][j];
        basic[i] = n+i;
        t[i][n] = b[i];
    }
    CP_FOR(j,n) nonbasic[j] = j;

    auto pivot = [&](int r, int s) {
        auto& row = t[r];
        row *= 1/std::exchange(row[s],1);
        CP_FOR(i,m+1) if (i != r && t[i][s])
            t[i] -= row*std::exchange(t[i][s],0);
        swap(basic[r],nonbasic[s]);
    };
    auto first = [](const Ints& ids, auto eligible) {
        int best = -1;
        CP_FOR(i,int(ids.size())) if (eligible(i) && (best < 0 || ids[i] < ids[best])) best = i;
        return best;
    };

    // Dual simplex with an all-zero objective finds a feasible basis.
    for (;;) {
        int r = first(basic,[&](int i) { return t[i][n] < -eps; });
        if (r < 0) break;
        int s = first(nonbasic,[&](int j) { return t[r][j] < -eps; });
        if (s < 0) return {Status::infeasible};
        pivot(r,s);
    }
    auto& objective = t[m];
    auto cost = [&](int id) { return id < n ? c[id] : 0; };
    CP_FOR(j,n) objective[j] = -cost(nonbasic[j]);
    CP_FOR(i,m) objective += t[i]*cost(basic[i]);

    for (;;) {
        int s = first(nonbasic,[&](int j) { return objective[j] < -eps; });
        if (s < 0) break;
        int r = -1;
        Real ratio = 0;
        CP_FOR(i,m) if (t[i][s] > eps) {
            auto q = t[i][n]/t[i][s];
            if (r < 0 || q < ratio-eps || (abs(q-ratio) <= eps && basic[i] < basic[r])) {
                r = i;
                ratio = q;
            }
        }
        if (r < 0) return {Status::unbounded};
        pivot(r,s);
    }
    RealVector x(n);
    CP_FOR(i,m) if (basic[i] < n) x[basic[i]] = t[i][n];
    return {Status::optimal,objective[n],std::move(x)};
}
} // namespace cp
#endif
