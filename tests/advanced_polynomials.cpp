// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

#include "numerical-algorithms/formal_power_series.hpp"
#include "numerical-algorithms/formal_series_composition.hpp"
#include "numerical-algorithms/polynomial_arithmetic.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;
using Series = std::vector<std::uint32_t>;

Series multiply(const Series& a, const Series& b, std::size_t count) {
    Series result(count);
    for (std::size_t i = 0; i < a.size() && i < count; ++i) {
        for (std::size_t j = 0; j < b.size() && j < count - i; ++j) {
            result[i + j] = (result[i + j] + static_cast<std::uint64_t>(a[i]) * b[j]) % mod;
        }
    }
    return result;
}

Series horner(const Series& a, const Series& b, std::size_t count) {
    Series result(count);
    for (auto term = a.rbegin(); term != a.rend(); ++term) {
        result = multiply(result, b, count);
        result[0] = (result[0] + static_cast<std::uint64_t>(*term)) % mod;
    }
    return result;
}

Series random_series(std::mt19937& random, std::size_t count) {
    Series result(count);
    for (auto& term : result) {
        term = random();
    }
    return result;
}

}  // namespace

void test_series_composition() {
    std::mt19937 random(14051);
    for (std::size_t count : {1, 2, 3, 4, 5, 8, 16, 17, 32, 33, 65}) {
        for (int sample = 0; sample < 8; ++sample) {
            auto f = random_series(random, random() % (count + 6));
            auto g = random_series(random, 2 + random() % (count + 8));
            g[0] = 2 * mod;
            g[1] = std::max(1U, g[1] % mod);
            for (auto& value : g) {
                value %= mod;
            }
            if (sample % 2 == 0) {
                assert(cp::compose_formal_power_series(f, g, count) == horner(f, g, count));
                const auto inverse = cp::revert_formal_power_series(g, count);
                Series identity(count);
                if (count > 1) {
                    identity[1] = 1;
                }
                assert(horner(g, inverse, count) == identity);
                assert(horner(inverse, g, count) == identity);
            } else {
                g[1] = 0;
                assert(cp::compose_formal_power_series(f, g, count) == horner(f, g, count));
            }
        }
    }
    assert(cp::compose_formal_power_series({1, 2}, {}, 4) == Series({1, 0, 0, 0}));
    assert(cp::compose_formal_power_series({}, {0, 1}, 4) == Series(4));
    assert(cp::compose_formal_power_series({1}, {1}, 0).empty());
    assert(cp::revert_formal_power_series({}, 0).empty());
    assert(cp::revert_formal_power_series({0, 1}, 8) == Series({0, 1, 0, 0, 0, 0, 0, 0}));
    try {
        cp::compose_formal_power_series({1}, {1}, 4);
        assert(false);
    } catch (const std::invalid_argument&) {
    }
    try {
        cp::revert_formal_power_series({0, mod, 1}, 4);
        assert(false);
    } catch (const std::invalid_argument&) {
    }
    try {
        cp::compose_formal_power_series({}, {}, (1U << 19) + 1);
        assert(false);
    } catch (const std::length_error&) {
    }
}

void test_series_square_root() {
    std::mt19937 random(17092);
    for (std::size_t count : {1, 2, 7, 32, 57, 130}) {
        for (std::size_t shift = 0; shift < 4; ++shift) {
            auto input = random_series(random, count);
            for (std::size_t i = 0; i < std::min(shift, count); ++i) {
                input[i] = mod;
            }
            for (auto& value : input) {
                value %= mod;
            }
            auto square = multiply(input, input, count);
            for (auto& coefficient : square) {
                coefficient += 2 * mod;
            }
            const auto answer = cp::sqrt_formal_power_series(square, count);
            assert(answer && answer->size() == count);
            assert(multiply(*answer, *answer, count) == multiply(input, input, count));
        }
    }
    assert(cp::sqrt_formal_power_series({0, 9}, 2) == std::nullopt);
    assert(cp::sqrt_formal_power_series({3}, 3) == std::nullopt);
    assert(cp::sqrt_formal_power_series({0, 0, 9, 12, 4}, 5) == Series({0, 3, 2, 0, 0}));
    assert(cp::sqrt_formal_power_series({mod}, 3) == Series(3));
    assert(cp::sqrt_formal_power_series({3}, 0) == Series{});
}

void test_polynomial_arithmetic() {
    std::mt19937 random(22041);
    for (std::size_t count : {1, 2, 16, 17, 31, 64, 119}) {
        for (int sample = 0; sample < 7; ++sample) {
            auto f = random_series(random, count);
            auto g = random_series(random, 1 + random() % (count + 3));
            const auto shift = static_cast<std::uint32_t>(random());
            assert(cp::polynomial_taylor_shift(f, shift) == horner(f, {shift % mod, 1}, count));

            for (auto& value : g) {
                value %= mod;
            }
            g.back() = std::max(1U, g.back());
            const auto [quotient, remainder] = cp::polynomial_divmod(f, g);
            assert(remainder.size() < g.size());
            auto recovered = multiply(quotient, g, count);
            for (std::size_t i = 0; i < remainder.size(); ++i) {
                recovered[i] = (recovered[i] + remainder[i]) % mod;
            }
            for (auto& value : f) {
                value %= mod;
            }
            assert(recovered == f);
        }
    }
    assert(cp::polynomial_taylor_shift({1, mod + 2, mod}, mod) == Series({1, 2, 0}));
    assert(cp::polynomial_taylor_shift({}, mod).empty());
    const auto [q, r] = cp::polynomial_divmod({7, 5, 2, mod}, {1, 1, 0});
    assert(q == Series({3, 2}) && r == Series({4}));
    const auto [zero, constant] = cp::polynomial_divmod({4, mod, 0}, {0, 1});
    assert(zero.empty() && constant == Series({4}));
    try {
        cp::polynomial_divmod({1}, {mod, 0});
        assert(false);
    } catch (const std::invalid_argument&) {
    }
}

int main() {
    test_series_composition();
    test_series_square_root();
    test_polynomial_arithmetic();
}
