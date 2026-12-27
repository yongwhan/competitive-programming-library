// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

#include "mathematics/modular_elimination.hpp"

namespace {

std::uint32_t determinant_by_permutations(const cp::ResidueMatrix& a, std::uint32_t mod) {
    std::vector<std::size_t> p(a.size());
    std::iota(p.begin(), p.end(), std::size_t{0});
    std::uint64_t sum = 0;
    do {
        std::uint64_t product = 1 % mod;
        bool negative = false;
        for (std::size_t i = 0; i < p.size(); ++i) {
            product = product * a[i][p[i]] % mod;
            for (std::size_t j = 0; j < i; ++j)
                if (p[j] > p[i]) negative = !negative;
        }
        sum = (sum + (negative ? mod - product : product)) % mod;
    } while (std::next_permutation(p.begin(), p.end()));
    return static_cast<std::uint32_t>(sum);
}

void test_modular_determinants() {
    assert(cp::modular_determinant({}, 12) == 1);
    assert(cp::modular_determinant({}, 1) == 0);
    assert(cp::modular_determinant({{2, 0}, {0, 3}}, 6) == 0);
    assert(cp::modular_determinant({{6, 2}, {4, 3}}, 12) == 10);
    std::mt19937 random(238);
    for (int trial = 0; trial < 600; ++trial) {
        const std::uint32_t mod = trial % 2 ? 1 + random() % 96 : UINT32_MAX;
        const std::size_t n = random() % 7;
        cp::ResidueMatrix a(n, std::vector<std::uint32_t>(n));
        for (auto& row : a)
            for (auto& x : row) x = random() % mod;
        assert(cp::modular_determinant(a, mod) == determinant_by_permutations(a, mod));
    }
}

void test_modular_inversion() {
    const auto empty = cp::modular_inverse({});
    assert(empty && empty->empty());
    assert(!cp::modular_inverse<7>({{2, 4}, {1, 2}}));
    std::mt19937 random(9851);
    constexpr std::uint32_t prime = 101;
    for (int trial = 0; trial < 300; ++trial) {
        const std::size_t n = 1 + random() % 8;
        cp::ResidueMatrix a(n, std::vector<std::uint32_t>(n));
        for (auto& row : a)
            for (auto& x : row) x = random() % prime;
        const auto inverse = cp::modular_inverse<prime>(a);
        assert(bool(inverse) == (cp::modular_rank<prime>(a) == n));
        if (!inverse) continue;
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) {
                std::uint32_t dot = 0;
                for (std::size_t k = 0; k < n; ++k)
                    dot = (dot + a[i][k] * (*inverse)[k][j]) % prime;
                assert(dot == (i == j));
            }
    }
}

void test_modular_system() {
    assert(cp::modular_rank({}) == 0);
    assert(cp::modular_rank<2>({{1, 1}, {1, 1}}) == 1);
    assert(cp::solve_modular_system({}, 3)->kernel.size() == 3);
    assert(cp::solve_modular_system({{0}}, 0)->particular.empty());
    assert(!cp::solve_modular_system({{1}}, 0));
    assert(cp::solve_modular_system<4294967291U>({{4294967290U, 2}}, 1)
               ->particular[0] == 4294967289U);

    constexpr int prime = 3;
    std::mt19937 random(401);
    auto power = [](std::size_t exponent) {
        int value = 1;
        while (exponent--) value *= prime;
        return value;
    };
    for (int trial = 0; trial < 700; ++trial) {
        const std::size_t rows = random() % 6, variables = random() % 6;
        cp::ResidueMatrix a(rows, std::vector<std::uint32_t>(variables + 1));
        for (auto& row : a)
            for (auto& x : row) x = random() % prime;
        std::vector<int> expected;
        for (int code = 0; code < power(variables); ++code) {
            bool valid = true;
            for (const auto& row : a) {
                std::uint32_t sum = 0;
                int digits = code;
                for (std::size_t j = 0; j < variables; ++j, digits /= prime)
                    sum += row[j] * (digits % prime);
                valid &= sum % prime == row.back();
            }
            if (valid) expected.push_back(code);
        }
        const auto solution = cp::solve_modular_system<prime>(a, variables);
        assert(bool(solution) == !expected.empty());
        if (!solution) continue;

        auto coefficients = a;
        for (auto& row : coefficients) row.pop_back();
        assert(cp::modular_rank<prime>(coefficients) + solution->kernel.size() == variables);
        std::vector<int> actual;
        for (int code = 0; code < power(solution->kernel.size()); ++code) {
            auto x = solution->particular;
            int digits = code;
            for (const auto& row : solution->kernel) {
                for (std::size_t j = 0; j < variables; ++j)
                    x[j] = (x[j] + row[j] * (digits % prime)) % prime;
                digits /= prime;
            }
            int encoded = 0;
            for (auto it = x.rbegin(); it != x.rend(); ++it) encoded = encoded * prime + *it;
            actual.push_back(encoded);
        }
        std::sort(actual.begin(), actual.end());
        assert(actual == expected);
    }
}

} // namespace

int main() {
    test_modular_system();
    test_modular_determinants();
    test_modular_inversion();
}
