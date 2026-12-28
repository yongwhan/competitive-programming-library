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
    int m = b.size(), n = c.size(), rhs = n+1;
    vector<Row> t(m+2,Row(n+2));
    Ints basic(m), nonbasic(n+1,-1);
    CP_FOR(i,m) {
        CP_FOR(j,n) t[i][j] = a[i][j];
        basic[i] = n+i;
        t[i][n] = -1;
        t[i][rhs] = b[i];
    }
    CP_FOR(j,n) { nonbasic[j] = j; t[m][j] = -c[j]; }
    t[m+1][n] = 1;

    auto pivot = [&](int r, int s) {
        auto& row = t[r];
        row *= 1/std::exchange(row[s],1);
        CP_FOR(i,m+2) if (i != r && t[i][s])
            t[i] -= row*std::exchange(t[i][s],0);
        swap(basic[r],nonbasic[s]);
    };

    int worst = 0;
    CP_FOR(i,m) if (t[i][rhs] < t[worst][rhs]) worst = i;
    int phase = m && t[worst][rhs] < -eps;
    if (phase) pivot(worst,n);
    for (; phase >= 0; --phase) {
        auto& objective = t[m+phase];
        for (;;) {
            int enter = n+1, leave = -1, best = n+m;
            CP_FOR(j,n+1) if (nonbasic[j] >= 0 && nonbasic[j] < best && objective[j] < -eps) {
                best = nonbasic[j];
                enter = j;
            }
            if (enter > n) break;
            Real ratio = 0;
            CP_FOR(i,m) if (t[i][enter] > eps && (phase || basic[i] >= 0)) {
                auto q = t[i][rhs]/t[i][enter];
                if (leave < 0 || q < ratio-eps || (abs(q-ratio) <= eps && basic[i] < basic[leave])) {
                    leave = i;
                    ratio = q;
                }
            }
            if (leave < 0) return {phase ? Status::infeasible : Status::unbounded};
            pivot(leave,enter);
        }
        if (!phase) break;
        if (abs(objective[rhs]) > eps) return {Status::infeasible};
        CP_FOR(i,m) if (basic[i] < 0) {
            int j = 0;
            CP_FOR(k,n+1) if (abs(t[i][k]) > abs(t[i][j])) j = k;
            if (abs(t[i][j]) > eps) pivot(i,j);
        }
    }
    RealVector x(n);
    CP_FOR(i,m) if (0 <= basic[i] && basic[i] < n) x[basic[i]] = t[i][rhs];
    return {Status::optimal,t[m][rhs],std::move(x)};
}
} // namespace cp
#endif
