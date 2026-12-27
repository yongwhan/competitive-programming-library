// SPDX-License-Identifier: MIT
#ifndef CP_MODULAR_ELIMINATION_HPP
#define CP_MODULAR_ELIMINATION_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using ResidueMatrix = std::vector<std::vector<std::uint32_t>>;

namespace elimination_detail {
inline void subtract_row(std::vector<std::uint32_t>& to,
                         const std::vector<std::uint32_t>& from,
                         std::size_t first, std::uint32_t factor, std::uint32_t mod) {
    for (std::size_t j = first; j < to.size(); ++j) {
        auto sub = std::uint32_t(std::uint64_t{factor} * from[j] % mod);
        to[j] = to[j] >= sub ? to[j] - sub : mod - (sub - to[j]);
    }
}

template<std::uint32_t Prime>
std::vector<std::size_t> reduce(ResidueMatrix& a, std::size_t variables) {
    static_assert(Prime > 1, "Prime must be a prime modulus");
    std::vector<std::size_t> pivots;
    for (std::size_t j = 0; j < variables && pivots.size() < a.size(); ++j) {
        const auto row = pivots.size();
        auto p = row;
        while (p < a.size() && !a[p][j]) ++p;
        if (p == a.size()) continue;
        std::swap(a[row], a[p]);

        std::uint64_t inverse = 1, base = a[row][j];
        for (auto e = Prime - 2; e; e >>= 1, base = base * base % Prime)
            if (e & 1) inverse = inverse * base % Prime;
        for (std::size_t k = j; k < a[row].size(); ++k)
            a[row][k] = inverse * a[row][k] % Prime;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (i != row && a[i][j]) subtract_row(a[i], a[row], j, a[i][j], Prime);
        pivots.push_back(j);
    }
    return pivots;
}
} // namespace elimination_detail

// All entries are normalized residues. Prime must be a prime.
template<std::uint32_t Prime = 998244353>
std::size_t modular_rank(ResidueMatrix a) {
    const auto columns = a.empty() ? 0 : a.front().size();
    return elimination_detail::reduce<Prime>(a, columns).size();
}

struct ModularLinearSolution {
    std::vector<std::uint32_t> particular;
    ResidueMatrix kernel;
};

// Rows of a are [A | b], with variables coefficient columns.
template<std::uint32_t Prime = 998244353>
std::optional<ModularLinearSolution> solve_modular_system(ResidueMatrix a,
                                                        std::size_t variables) {
    const auto pivots = elimination_detail::reduce<Prime>(a, variables);
    for (std::size_t i = pivots.size(); i < a.size(); ++i)
        if (a[i][variables]) return std::nullopt;
    ModularLinearSolution result;
    result.particular.resize(variables);
    for (std::size_t i = 0; i < pivots.size(); ++i)
        result.particular[pivots[i]] = a[i][variables];
    for (std::size_t j = 0, i = 0; j < variables; ++j) {
        if (i < pivots.size() && pivots[i] == j) { ++i; continue; }
        auto& v = result.kernel.emplace_back(variables);
        v[j] = 1;
        for (std::size_t k = 0; k < pivots.size(); ++k)
            if (a[k][j]) v[pivots[k]] = Prime - a[k][j];
    }
    return result;
}

// Augment A with I and reduce only the coefficient columns.
template<std::uint32_t Prime = 998244353>
std::optional<ResidueMatrix> modular_inverse(ResidueMatrix a) {
    const auto n = a.size();
    for (std::size_t i = 0; i < n; ++i) {
        assert(a[i].size() == n);
        a[i].resize(2*n);
        a[i][n+i] = 1;
    }
    if (elimination_detail::reduce<Prime>(a, n).size() != n) return std::nullopt;
    for (auto& row : a) row.erase(row.begin(), row.begin() + n);
    return a;
}

// Square matrix, normalized residues. Composite moduli are allowed.
inline std::uint32_t modular_determinant(ResidueMatrix a, std::uint32_t mod = 998244353) {
    assert(mod > 0);
    std::uint64_t det = 1 % mod;
    bool negative = false;
    for (std::size_t j = 0; j < a.size(); ++j) {
        for (std::size_t i = j + 1; i < a.size(); ++i) {
            // Euclidean steps use row additions and swaps, even for nonunit pivots.
            while (a[i][j]) {
                auto q = a[j][j] / a[i][j];
                if (q) elimination_detail::subtract_row(a[j], a[i], j, q, mod);
                std::swap(a[j], a[i]);
                negative = !negative;
            }
        }
        if (!a[j][j]) return 0;
        det = det * a[j][j] % mod;
    }
    return negative && det ? mod - det : det;
}
} // namespace cp
#endif
