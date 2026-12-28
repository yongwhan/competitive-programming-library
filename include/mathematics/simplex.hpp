// SPDX-License-Identifier: MIT
#ifndef CP_SIMPLEX_HPP
#define CP_SIMPLEX_HPP
#include <cmath>
#include <utility>
#include <vector>

namespace cp {
using RealVector = std::vector<long double>;
using RealMatrix = std::vector<RealVector>;

enum class LinearProgramStatus { optimal, infeasible, unbounded };
struct LinearProgramResult {
    LinearProgramStatus status;
    long double value = 0;
    RealVector x{};
};

// Maximize c*x subject to A*x <= b and x >= 0.
inline LinearProgramResult simplex(const RealMatrix& a,
    const RealVector& b, const RealVector& c,
    long double eps = 1e-12L) {
    using Status = LinearProgramStatus;
    const int m = int(b.size()), n = int(c.size()), rhs = n+1;
    RealMatrix t = a;
    t.resize(m+2, RealVector(n+2));
    std::vector<int> basic(m), nonbasic(n+1);
    nonbasic[n] = -1;
    for (int i = 0; i < m; ++i) {
        basic[i] = n+i;
        t[i].push_back(-1);
        t[i].push_back(b[i]);
    }
    for (int j = 0; j < n; ++j) { nonbasic[j] = j; t[m][j] = -c[j]; }
    t[m+1][n] = 1;

    auto pivot = [&](int r, int s) {
        auto& row = t[r];
        const auto inverse = 1/row[s];
        for (auto& other : t) if (&other != &row && other[s]) {
            const auto factor = other[s]*inverse;
            for (int j = 0; j <= rhs; ++j) if (j != s) other[j] -= row[j]*factor;
            other[s] = -factor;
        }
        for (int j = 0; j <= rhs; ++j) if (j != s) row[j] *= inverse;
        row[s] = inverse;
        std::swap(basic[r], nonbasic[s]);
    };
    auto optimize = [&](int objective) {
        for (;;) {
            int s = -1, r = -1, entering = n+m;
            // Bland's rule picks the lowest index among eligible variables.
            for (int j = 0; j <= n; ++j) {
                int id = nonbasic[j];
                if (id >= 0 && id < entering && t[objective][j] < -eps) {
                    s = j;
                    entering = id;
                }
            }
            if (s < 0) return true;
            long double ratio = 0;
            for (int i = 0; i < m; ++i) {
                auto& row = t[i];
                if (row[s] <= eps || (objective == m && basic[i] == -1)) continue;
                auto q = row[rhs]/row[s];
                if (r < 0 || q < ratio-eps ||
                    (std::abs(q-ratio) <= eps && basic[i] < basic[r])) {
                    r = i;
                    ratio = q;
                }
            }
            if (r < 0) return false;
            pivot(r,s);
        }
    };

    int worst = 0;
    for (int i = 1; i < m; ++i)
        if (t[i][rhs] < t[worst][rhs]) worst = i;
    if (m && t[worst][rhs] < -eps) {
        pivot(worst, n);
        if (!optimize(m+1) || std::abs(t[m+1][rhs]) > eps)
            return {Status::infeasible};
        for (int i = 0; i < m; ++i) if (basic[i] == -1) {
            int s = 0;
            for (int j = 1; j <= n; ++j)
                if (std::abs(t[i][j]) > std::abs(t[i][s])) s = j;
            if (std::abs(t[i][s]) > eps) pivot(i, s);
        }
    }
    if (!optimize(m)) return {Status::unbounded};
    LinearProgramResult result{Status::optimal, t[m][rhs], RealVector(n)};
    for (int i = 0; i < m; ++i)
        if (0 <= basic[i] && basic[i] < n) result.x[basic[i]] = t[i][rhs];
    return result;
}
} // namespace cp
#endif
