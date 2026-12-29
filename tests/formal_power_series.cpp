// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

#include "numerical-algorithms/formal_power_series.hpp"
#include "numerical-algorithms/polynomial_summation.hpp"
#include "numerical-algorithms/sparse_formal_power_series.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;
using Series = std::vector<std::uint32_t>;

Series slow_exp(const Series& f, std::size_t count) {
    Series answer(count);
    answer[0] = 1;
    for (std::size_t i = 1; i < count; ++i) {
        std::uint64_t sum = 0;
        for (std::size_t j = 1; j <= i && j < f.size(); ++j) {
            sum = (sum + (j * static_cast<std::uint64_t>(f[j]) % mod) * answer[i - j]) % mod;
        }
        answer[i] = sum * cp::modular_power<mod>(i, mod - 2) % mod;
    }
    return answer;
}

Series slow_power(const Series& f, int exponent, std::size_t count) {
    Series result(count);
    result[0] = 1;
    for (int k = 0; k < exponent; ++k) {
        Series next(count);
        for (std::size_t i = 0; i < count; ++i) {
            for (std::size_t j = 0; j < f.size() && j < count - i; ++j) {
                next[i + j] = (next[i + j] + static_cast<std::uint64_t>(result[i]) * f[j]) % mod;
            }
        }
        result.swap(next);
    }
    return result;
}
}  // namespace

void test_formal_series_operations() {
    std::mt19937 random(4950);
    for (std::size_t count : {1, 2, 17, 33, 65, 135}) {
        for (int sample = 0; sample < 12; ++sample) {
            Series input(1 + random() % (2 * count));
            for (auto& value : input) {
                value = random();
            }
            input[0] = 2 * mod;
            const auto exp = cp::exp_formal_power_series(input, count);
            assert(exp == slow_exp(input, count));
            auto log = cp::log_formal_power_series(exp, count);
            input.resize(count);
            for (auto& term : input) {
                term %= mod;
            }
            assert(log == input);
            input[0] = sample % 3 == 0 ? 0 : 3 * mod + 2;
            if (input.size() > 1 && sample % 3 == 0) {
                input[1] = mod;
            }
            const int exponent = sample % 7;
            assert(cp::pow_formal_power_series(input, exponent, count) ==
                   slow_power(input, exponent, count));
        }
    }
    assert(cp::log_formal_power_series({mod + 1, 1}, 3) == Series({0, 1, 499122176}));
    assert(cp::exp_formal_power_series({}, 3) == Series({1, 0, 0}));
    assert(cp::pow_formal_power_series({}, 0, 3) == Series({1, 0, 0}));
    const auto huge = std::numeric_limits<std::uint64_t>::max();
    assert(cp::pow_formal_power_series({0, 1}, huge, 3) == Series(3));
    assert(cp::pow_formal_power_series({1, 1}, huge, 2) == Series({1, static_cast<std::uint32_t>(huge % mod)}));
    assert(cp::log_formal_power_series({}, 0).empty());
    assert(cp::exp_formal_power_series({1}, 0).empty());
    assert(cp::pow_formal_power_series({1}, huge, 0).empty());
    try {
        cp::log_formal_power_series({0, 1}, 2);
        assert(false);
    } catch (const std::invalid_argument&) {
    }
    try {
        cp::exp_formal_power_series({1}, 1);
        assert(false);
    } catch (const std::invalid_argument&) {
    }
    try {
        cp::pow_formal_power_series({1}, 0, (1 << 22) + 1);
        assert(false);
    } catch (const std::length_error&) {
    }
}

void test_sparse_formal_power_series() {
    assert(cp::invert_sparse_formal_power_series({}, 0).empty());
    assert(cp::log_sparse_formal_power_series({{0, 1}}, 8) == Series(8));
    assert(cp::exp_sparse_formal_power_series({{0, mod}, {12, 1}}, 2) == Series({1, 0}));
    for (std::size_t n : {1, 2, 15, 16, 17, 35, 67, 129}) {
        cp::SparseSeries terms{{0, mod + 1}, {1, mod - 1}, {9, 13}, {24, 0}, {64, mod + 23}};
        Series dense(n);
        for (const auto& [degree, coefficient] : terms) {
            if (degree < n) dense[degree] = coefficient;
        }
        assert(cp::invert_sparse_formal_power_series(terms, n) == cp::invert_formal_power_series(dense, n));
        assert(cp::log_sparse_formal_power_series(terms, n) == cp::log_formal_power_series(dense, n));
        terms.erase(terms.begin());
        dense[0] = 0;
        assert(cp::exp_sparse_formal_power_series(terms, n) == cp::exp_formal_power_series(dense, n));
    }
    try {
        cp::exp_sparse_formal_power_series({{2, 1}, {2, 3}}, 10);
        assert(false);
    } catch (const std::invalid_argument&) {
    }
}

void test_sparse_series_powers_and_roots() {
    assert(cp::pow_sparse_formal_power_series({}, 0, 3) == Series({1, 0, 0}));
    assert(cp::pow_sparse_formal_power_series({{1, 2}}, 1'000'000'000'000'000'000ULL, 8) == Series(8));
    assert(cp::sqrt_sparse_formal_power_series({}, 10) == Series(10));
    assert(!cp::sqrt_sparse_formal_power_series({{1, 1}}, 8));
    assert(!cp::sqrt_sparse_formal_power_series({{2, 3}}, 8));
    for (std::size_t count : {1, 2, 17, 64, 129}) {
        for (std::size_t shift : {0, 2, 4}) {
            const cp::SparseSeries terms{{shift, 9}, {shift + 1, mod - 2}, {shift + 7, 11}};
            Series dense(count);
            for (const auto& [degree, coefficient] : terms) {
                if (degree < count) dense[degree] = coefficient;
            }
            assert(cp::sqrt_sparse_formal_power_series(terms, count) == cp::sqrt_formal_power_series(dense, count));
            for (auto exponent : {0ULL, 1ULL, 7ULL, 1'000'000'000'000'000'000ULL}) {
                assert(cp::pow_sparse_formal_power_series(terms, exponent, count) ==
                       cp::pow_formal_power_series(dense, exponent, count));
            }
        }
    }
}

void test_polynomial_summation() {
    assert(cp::bernoulli_numbers(0).empty());
    assert(cp::bernoulli_numbers(4) == Series({1, 499122176, 166374059, 0}));
    assert(cp::polynomial_prefix_sum({}) == Series({0}));
    const auto evaluate = [](const Series& input, std::uint64_t x) {
        std::uint64_t result = 0;
        for (auto it = input.rbegin(); it != input.rend(); ++it) result = (result * x + *it) % mod;
        return result;
    };
    const Series f{5, 7, mod - 1, 14, 15, 0};
    const auto g = cp::polynomial_prefix_sum(f);
    assert(g.size() == f.size() + 1 && g.front() == 0 && g.back() == 0);
    for (std::uint64_t x : {0, 1, 4, 21, 998244352}) {
        assert((evaluate(g, x + 1) + mod - evaluate(g, x)) % mod == evaluate(f, x));
    }
}

int main() {
    test_formal_series_operations();
    test_sparse_formal_power_series();
    test_sparse_series_powers_and_roots();
    test_polynomial_summation();
}
