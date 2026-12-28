// SPDX-License-Identifier: MIT
#ifndef CP_SIMPLEX_HPP
#define CP_SIMPLEX_HPP
#include <cmath>
#include <numeric>
#include <utility>
#include <vector>

namespace cp {
using RealMatrix = std::vector<std::vector<long double>>;

enum class LinearProgramStatus { optimal, infeasible, unbounded };
struct LinearProgramResult {
    LinearProgramStatus status;
    long double value = 0;
    std::vector<long double> x;
};

// Maximize c*x subject to A*x <= b and x >= 0.
inline LinearProgramResult simplex(const RealMatrix& a,
    const std::vector<long double>& b, const std::vector<long double>& c,
    long double eps = 1e-12L) {
    using Status = LinearProgramStatus;
    const int m = int(b.size()), n = int(c.size()), rhs = n+1;
    RealMatrix t(m+2, std::vector<long double>(n+2));
    std::vector<int> basic(m), nonbasic(n+1);
    std::iota(basic.begin(), basic.end(), n);
    std::iota(nonbasic.begin(), nonbasic.end(), 0);
    nonbasic[n] = -1;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) t[i][j] = a[i][j];
        t[i][n] = -1;
        t[i][rhs] = b[i];
    }
    for (int j = 0; j < n; ++j) t[m][j] = -c[j];
    t[m+1][n] = 1;

    auto pivot = [&](int r, int s) {
        const auto inverse = 1 / t[r][s];
        for (int i = 0; i < m+2; ++i) if (i != r && t[i][s]) {
            const auto factor = t[i][s] * inverse;
            for (int j = 0; j <= rhs; ++j)
                if (j != s) t[i][j] -= t[r][j] * factor;
            t[i][s] = -factor;
        }
        for (int j = 0; j <= rhs; ++j) if (j != s) t[r][j] *= inverse;
        t[r][s] = inverse;
        std::swap(basic[r], nonbasic[s]);
    };
    auto optimize = [&](int objective) {
        for (;;) {
            int s = -1, r = -1;
            // Bland's rule: lowest variable ID among eligible choices.
            for (int j = 0; j <= n; ++j)
                if (nonbasic[j] != -1 && t[objective][j] < -eps &&
                    (s == -1 || nonbasic[j] < nonbasic[s])) s = j;
            if (s == -1) return true;
            long double ratio = 0;
            for (int i = 0; i < m; ++i) {
                if (t[i][s] <= eps || (objective == m && basic[i] == -1)) continue;
                const auto candidate = t[i][rhs] / t[i][s];
                if (r == -1 || candidate < ratio-eps ||
                    (std::abs(candidate-ratio) <= eps && basic[i] < basic[r])) {
                    r = i;
                    ratio = candidate;
                }
            }
            if (r == -1) return false;
            pivot(r, s);
        }
    };

    int worst = 0;
    for (int i = 1; i < m; ++i)
        if (t[i][rhs] < t[worst][rhs]) worst = i;
    if (m && t[worst][rhs] < -eps) {
        pivot(worst, n);
        if (!optimize(m+1) || std::abs(t[m+1][rhs]) > eps)
            return {Status::infeasible, 0, {}};
        for (int i = 0; i < m; ++i) if (basic[i] == -1) {
            int s = 0;
            for (int j = 1; j <= n; ++j)
                if (std::abs(t[i][j]) > std::abs(t[i][s])) s = j;
            if (std::abs(t[i][s]) > eps) pivot(i, s);
        }
    }
    if (!optimize(m)) return {Status::unbounded, 0, {}};
    LinearProgramResult result{Status::optimal, t[m][rhs], std::vector<long double>(n)};
    for (int i = 0; i < m; ++i)
        if (0 <= basic[i] && basic[i] < n) result.x[basic[i]] = t[i][rhs];
    return result;
}
} // namespace cp
#endif
