// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

#include "numerical-algorithms/multipoint_evaluation.hpp"

namespace {

constexpr std::uint64_t modulus = 998244353;

std::uint32_t horner(const std::vector<std::uint32_t>& coefficients, std::uint32_t x) {
    std::uint64_t value = 0;
    for (auto i = coefficients.size(); i-- > 0;) {
        value = (value * x + coefficients[i]) % modulus;
    }
    return static_cast<std::uint32_t>(value);
}

void test_multipoint_against_horner() {
    assert(cp::multipoint_evaluation({1, 2}, {}).empty());
    assert((cp::multipoint_evaluation({}, {1, 2}) == std::vector<std::uint32_t>{0, 0}));
    assert((cp::multipoint_evaluation({2, 3, 4}, {0, 2, 2, 998244352}) ==
            std::vector<std::uint32_t>{2, 24, 24, 3}));

    std::mt19937 rng(73183);
    for (auto n : {0, 1, 15, 16, 17, 31, 32, 33, 64, 65, 193, 1025, 8193}) {
        for (auto m : {1, 15, 16, 17, 29, 32, 33, 65, 137, 513}) {
            std::vector<std::uint32_t> coefficients(n), points(m);
            for (auto& coefficient : coefficients) {
                coefficient = static_cast<std::uint32_t>(rng());
            }
            for (auto& point : points) {
                point = static_cast<std::uint32_t>(rng());
            }
            if (n > 2 && m % 2 != 0) {
                coefficients.back() = static_cast<std::uint32_t>(modulus);
            }
            points.front() = 0;
            if (m > 3) {
                points[1] = std::numeric_limits<std::uint32_t>::max();
                points[2] = points[1] % modulus;
                points.back() = 0;
            }
            const auto values = cp::multipoint_evaluation(coefficients, points);
            assert(values.size() == points.size());
            for (std::size_t i = 0; i < points.size(); ++i) {
                assert(values[i] == horner(coefficients, points[i]));
            }
        }
    }
}

void test_interpolation_against_horner() {
    assert(cp::polynomial_interpolation({}, {}).empty());
    assert((cp::polynomial_interpolation({2, 0, 1}, {9, 3, 6}) ==
            std::vector<std::uint32_t>{3, 3, 0}));
    for (const auto& points : {std::vector<std::uint32_t>{1},
                               std::vector<std::uint32_t>{4, 998244357}}) {
        bool rejected = false;
        try {
            cp::polynomial_interpolation(points, {1, 2});
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        assert(rejected);
    }

    std::mt19937 rng(48422);
    for (std::size_t n : {1, 15, 16, 17, 31, 32, 33, 259, 1025}) {
        std::vector<std::uint32_t> coefficients(n), points(n), values(n);
        for (std::size_t i = 0; i < n; ++i) {
            coefficients[i] = rng() % modulus;
            points[i] = static_cast<std::uint32_t>(4 * modulus - n + i);
        }
        if (n > 1) coefficients.back() = 0;
        std::shuffle(points.begin(), points.end(), rng);
        for (std::size_t i = 0; i < n; ++i) values[i] = horner(coefficients, points[i]);
        assert(cp::polynomial_interpolation(points, values) == coefficients);
    }
}

void test_geometric_points() {
    assert(cp::multipoint_evaluation_geometric({1, 2}, 4, 5, 0).empty());
    assert((cp::multipoint_evaluation_geometric({}, 4, 5, 2) == std::vector<std::uint32_t>{0, 0}));
    assert((cp::multipoint_evaluation_geometric({2, 3}, 4, 0, 3) ==
            std::vector<std::uint32_t>{14, 2, 2}));
    assert((cp::multipoint_evaluation_geometric({2, 3}, 0, 5, 3) ==
            std::vector<std::uint32_t>{2, 2, 2}));
    assert((cp::multipoint_evaluation_geometric({2, 3}, 4, 1, 3) ==
            std::vector<std::uint32_t>{14, 14, 14}));
    assert(cp::polynomial_interpolation_geometric({}, 0, 0).empty());
    assert((cp::polynomial_interpolation_geometric({14, 2}, 4, 0) ==
            std::vector<std::uint32_t>{2, 3}));

    bool rejected = false;
    try {
        cp::polynomial_interpolation_geometric({1, 2, 3}, 4, modulus - 1);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);

    std::mt19937 random(23319);
    for (std::size_t n : {1, 2, 15, 16, 17, 63, 64, 65, 259}) {
        const auto first = static_cast<std::uint32_t>(1 + random() % (modulus - 1));
        constexpr std::uint32_t ratio = 3;
        std::vector<std::uint32_t> coefficients(n), expected(n + 5);
        for (auto& value : coefficients) value = random() % modulus;
        auto point = first;
        for (auto& value : expected) {
            value = horner(coefficients, point);
            point = point * std::uint64_t{ratio} % modulus;
        }
        assert(cp::multipoint_evaluation_geometric(coefficients, first, ratio, expected.size()) == expected);
        expected.resize(n);
        assert(cp::polynomial_interpolation_geometric(expected, first, ratio) == coefficients);
    }
}

void test_newton_basis() {
    assert(cp::monomial_to_newton_basis({}, {}).empty());
    assert((cp::monomial_to_newton_basis({3, 2, 1}, {1, 1, 1}) ==
            std::vector<std::uint32_t>{6, 4, 1}));
    std::mt19937 random(53901);
    for (std::size_t n : {1, 16, 17, 32, 33, 65, 257}) {
        std::vector<std::uint32_t> points(n), monomial(n);
        for (auto& value : points) value = random() % 5;
        for (auto& value : monomial) value = random() % modulus;
        monomial.back() = 0;
        const auto coefficients = cp::monomial_to_newton_basis(monomial, points);
        assert(coefficients.size() == n);
        for (std::uint32_t x : {0, 2, 7, 998244352}) {
            std::uint64_t value = 0, basis = 1;
            for (std::size_t i = 0; i < n; ++i) {
                value = (value + coefficients[i] * basis) % modulus;
                basis = basis * (x + modulus - points[i]) % modulus;
            }
            assert(value == horner(monomial, x));
        }
    }
}

std::uint64_t power(std::uint64_t base, std::size_t exponent) {
    std::uint64_t value = 1;
    for (; exponent > 0; exponent /= 2) {
        if (exponent % 2 != 0) {
            value = value * base % modulus;
        }
        base = base * base % modulus;
    }
    return value;
}

void test_multipoint_sparse_at_scale() {
    constexpr std::size_t degree = 32768;
    std::vector<std::uint32_t> coefficients(degree + 1);
    coefficients[0] = 123;
    coefficients[7] = 955;
    coefficients[degree] = 19;
    std::vector<std::uint32_t> points(degree + 103);
    for (std::size_t i = 0; i < points.size(); ++i) {
        points[i] = static_cast<std::uint32_t>(i * std::uint64_t{137981} % modulus);
    }
    const auto values = cp::multipoint_evaluation(coefficients, points);
    assert(values.size() == points.size());
    for (std::size_t i = 0; i < points.size(); ++i) {
        assert(values[i] == (123 + 955 * power(points[i], 7) + 19 * power(points[i], degree)) % modulus);
    }
}

}  // namespace

int main() {
    test_multipoint_against_horner();
    test_multipoint_sparse_at_scale();
    test_interpolation_against_horner();
    test_geometric_points();
    test_newton_basis();
}
