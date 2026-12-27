// SPDX-License-Identifier: MIT
#ifndef CP_REAL_LINEAR_SYSTEM_HPP
#define CP_REAL_LINEAR_SYSTEM_HPP
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using RealMatrix = std::vector<std::vector<long double>>;

struct RealLinearSolution {
    std::vector<long double> particular;
    RealMatrix kernel;
};

// Input [A | b]. The kernel rows correspond to the free columns in order.
inline std::optional<RealLinearSolution> solve_real_system(
    RealMatrix a, std::size_t variables, long double eps = 1e-12L) {
    for (auto& row : a) {
        long double scale = 0;
        for (std::size_t j = 0; j < variables; ++j)
            scale = std::max(scale, std::abs(row[j]));
        if (scale) for (auto& x : row) x /= scale;
    }

    std::vector<std::size_t> pivots;
    for (std::size_t j = 0; j < variables && pivots.size() < a.size(); ++j) {
        auto r = pivots.size(), p = r;
        for (auto i = r+1; i < a.size(); ++i)
            if (std::abs(a[i][j]) > std::abs(a[p][j])) p = i;
        if (std::abs(a[p][j]) <= eps) continue;
        std::swap(a[r], a[p]);
        const auto inverse = 1 / a[r][j];
        for (auto k = j+1; k <= variables; ++k) a[r][k] *= inverse;
        a[r][j] = 1;
        for (std::size_t i = 0; i < a.size(); ++i) if (i != r && a[i][j]) {
            auto factor = a[i][j];
            for (auto k = j+1; k <= variables; ++k) a[i][k] -= factor * a[r][k];
            a[i][j] = 0;
        }
        pivots.push_back(j);
    }
    for (auto i = pivots.size(); i < a.size(); ++i)
        if (std::abs(a[i][variables]) > eps) return std::nullopt;

    RealLinearSolution x;
    x.particular.resize(variables);
    for (std::size_t i = 0; i < pivots.size(); ++i)
        x.particular[pivots[i]] = a[i][variables];
    for (std::size_t j = 0, i = 0; j < variables; ++j) {
        if (i < pivots.size() && pivots[i] == j) { ++i; continue; }
        auto& v = x.kernel.emplace_back(variables);
        v[j] = 1;
        for (std::size_t k = 0; k < pivots.size(); ++k) v[pivots[k]] = -a[k][j];
    }
    return x;
}
} // namespace cp
#endif
