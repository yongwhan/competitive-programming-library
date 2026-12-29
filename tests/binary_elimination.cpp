// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <vector>

#include "mathematics/binary_elimination.hpp"
#include "mathematics/binary_matrix_operations.hpp"

namespace {

void test_binary_systems() {
    std::mt19937 random(99190);
    assert(cp::binary_rank(cp::BinaryMatrix(500, 0)) == 0);
    assert(cp::binary_rank(cp::BinaryMatrix(0, 500)) == 0);
    const cp::BinaryMatrix empty(0, 0);
    assert(cp::binary_inverse(empty)->rows() == 0);
    for (int trial = 0; trial < 900; ++trial) {
        const auto n = random() % 7, m = random() % 8;
        cp::BinaryMatrix a(n, m + 1), coefficients(n, m);
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j <= m; ++j) if (random() & 1) {
                a.set(i, j);
                if (j < m) coefficients.set(i, j);
            }
        std::vector<unsigned> expected;
        unsigned homogeneous = 0;
        for (unsigned x = 0; x < (1U << m); ++x) {
            bool valid = true, kernel = true;
            for (std::size_t i = 0; i < n; ++i) {
                bool dot = false;
                for (std::size_t j = 0; j < m; ++j)
                    if ((x >> j) & 1) dot ^= a.test(i, j);
                valid &= dot == a.test(i, m);
                kernel &= !dot;
            }
            if (valid) expected.push_back(x);
            if (kernel) ++homogeneous;
        }
        const auto rank = cp::binary_rank(coefficients);
        assert(homogeneous == (1U << (m - rank)));
        const auto solution = cp::solve_binary_system(a);
        assert(bool(solution) == !expected.empty());
        if (!solution) continue;
        assert(solution->rows() == m - rank + 1);
        std::vector<unsigned> actual;
        for (unsigned mask = 0; mask < homogeneous; ++mask) {
            unsigned x = 0;
            for (std::size_t j = 0; j < m; ++j) {
                bool bit = solution->test(0, j);
                for (std::size_t k = 1; k < solution->rows(); ++k)
                    if ((mask >> (k - 1)) & 1) bit ^= solution->test(k, j);
                if (bit) x |= 1U << j;
            }
            actual.push_back(x);
        }
        std::sort(actual.begin(), actual.end());
        assert(actual == expected);
    }
}

void test_binary_word_boundaries() {
    for (const auto n : {1U, 63U, 64U, 65U, 127U, 128U, 129U}) {
        cp::BinaryMatrix a(n, n), augmented(n, n + 1);
        for (std::size_t i = 0; i < n; ++i) {
            a.set(i, n - 1 - i);
            augmented.set(i, n - 1 - i);
            if (i + 1 < n) {
                a.set(i, n - 2 - i);
                augmented.set(i, n - 2 - i);
            }
            if (i + 1 == n) augmented.set(i, n);
        }
        const auto inverse = cp::binary_inverse(a);
        assert(inverse && cp::binary_rank(a) == n);
        const auto x = cp::solve_binary_system(augmented);
        assert(x && x->rows() == 1);
        for (std::size_t i = 0; i < n; ++i) {
            assert(x->test(0, i));
            for (std::size_t j = 0; j < n; ++j) {
                bool dot = false;
                for (std::size_t k = 0; k < n; ++k)
                    dot ^= a.test(i, k) && inverse->test(k, j);
                assert(dot == (i == j));
            }
        }
    }
    assert(!cp::binary_inverse(cp::BinaryMatrix(65, 65)));
}

void test_binary_product() {
    const auto zero = cp::binary_product(cp::BinaryMatrix(3, 0), cp::BinaryMatrix(0, 9));
    assert(zero.rows() == 3 && zero.cols() == 9 && !zero.test(2, 8));
    std::mt19937 random(107194);
    for (std::size_t inner : {1, 7, 8, 9, 63, 64, 65, 127, 128, 129}) {
        cp::BinaryMatrix a(11, inner), b(inner, 67);
        for (std::size_t i = 0; i < a.rows(); ++i) {
            for (std::size_t k = 0; k < inner; ++k) if (random() & 1U) a.set(i, k);
        }
        for (std::size_t k = 0; k < inner; ++k) {
            for (std::size_t j = 0; j < b.cols(); ++j) if (random() & 1U) b.set(k, j);
        }
        const auto product = cp::binary_product(a, b);
        assert(product.rows() == a.rows() && product.cols() == b.cols());
        for (std::size_t i = 0; i < a.rows(); ++i) {
            for (std::size_t j = 0; j < b.cols(); ++j) {
                bool expected = false;
                for (std::size_t k = 0; k < inner; ++k) expected ^= a.test(i, k) && b.test(k, j);
                assert(product.test(i, j) == expected);
            }
        }
    }
}

void test_binary_basis_intersection() {
    assert(cp::binary_basis_intersection({}, {1, 2}).empty());
    assert(cp::binary_basis_intersection({1, 2}, {4, 8}).empty());
    assert((cp::binary_basis_intersection({3, 12}, {6, 9}) == std::vector<std::uint32_t>{15}));
    constexpr std::uint32_t high = std::uint32_t{1} << 31;
    assert((cp::binary_basis_intersection({high}, {1, high | 1}) == std::vector<std::uint32_t>{high}));
}

} // namespace

int main() {
    test_binary_systems();
    test_binary_word_boundaries();
    test_binary_product();
    test_binary_basis_intersection();
}
