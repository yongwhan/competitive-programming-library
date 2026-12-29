// SPDX-License-Identifier: MIT
#ifndef CP_BINARY_ELIMINATION_HPP
#define CP_BINARY_ELIMINATION_HPP
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace cp {
class BinaryMatrix {
    std::size_t r, c, words;
    std::vector<std::uint64_t> data;

    friend BinaryMatrix binary_product(const BinaryMatrix& left, const BinaryMatrix& right);

public:
    BinaryMatrix(std::size_t rows, std::size_t cols)
        : r(rows), c(cols), words(cols/64 + (cols%64 != 0)), data(r*words) {}
    std::size_t rows() const { return r; }
    std::size_t cols() const { return c; }
    bool test(std::size_t i, std::size_t j) const {
        return (data[i*words + j/64] >> (j%64)) & 1;
    }
    void set(std::size_t i, std::size_t j) {
        data[i*words + j/64] |= std::uint64_t{1} << (j%64);
    }

    // Reduce the first limit columns and apply row operations to trailing columns.
    std::vector<std::size_t> reduce(std::size_t limit) {
        assert(limit <= c);
        std::vector<std::size_t> pivots;
        for (std::size_t j = 0; j < limit && pivots.size() < r; ++j) {
            const auto i = pivots.size();
            auto p = i;
            while (p < r && !test(p, j)) ++p;
            if (p == r) continue;
            auto pivot = data.begin() + i*words;
            if (p != i) std::swap_ranges(pivot, pivot + words, data.begin() + p*words);
            for (std::size_t k = 0; k < r; ++k) if (k != i && test(k, j)) {
                auto row = data.begin() + k*words;
                for (auto w = j/64; w < words; ++w) row[w] ^= pivot[w];
            }
            pivots.push_back(j);
        }
        return pivots;
    }
};

// Multiply packed binary matrices. The inner dimensions must agree.
inline BinaryMatrix binary_product(const BinaryMatrix& left, const BinaryMatrix& right) {
    assert(left.c == right.r);
    BinaryMatrix result(left.r, right.c);
    if (left.r == 0 || right.words == 0) return result;

    constexpr std::size_t block = 8;
    std::vector<std::uint64_t> combinations((std::size_t{1} << block) * right.words);
    for (std::size_t begin = 0; begin < left.c; begin += block) {
        const auto width = std::min(block, left.c - begin);
        // Tabulate the xor of every subset of these right-hand rows.
        for (std::size_t bit = 0; bit < width; ++bit) {
            const auto row = right.data.begin() + (begin + bit) * right.words;
            const auto top = std::size_t{1} << bit;
            for (std::size_t mask = 0; mask < top; ++mask) {
                const auto previous = combinations.begin() + mask * right.words;
                auto next = combinations.begin() + (mask + top) * right.words;
                for (std::size_t w = 0; w < right.words; ++w) next[w] = previous[w] ^ row[w];
            }
        }
        const auto mask = (std::uint64_t{1} << width) - 1;
        for (std::size_t i = 0; i < left.r; ++i) {
            const auto code = (left.data[i * left.words + begin / 64] >> (begin % 64)) & mask;
            const auto add = combinations.begin() + code * right.words;
            auto out = result.data.begin() + i * right.words;
            for (std::size_t w = 0; w < right.words; ++w) out[w] ^= add[w];
        }
    }
    return result;
}

inline std::size_t binary_rank(BinaryMatrix a) {
    return a.reduce(a.cols()).size();
}

// Input [A | b]. Output rows are one solution followed by a kernel basis.
inline std::optional<BinaryMatrix> solve_binary_system(BinaryMatrix a) {
    assert(a.cols() > 0);
    const auto n = a.cols() - 1;
    const auto p = a.reduce(n);
    for (auto i = p.size(); i < a.rows(); ++i)
        if (a.test(i, n)) return std::nullopt;
    BinaryMatrix x(1 + n - p.size(), n);
    for (std::size_t i = 0; i < p.size(); ++i)
        if (a.test(i, n)) x.set(0, p[i]);
    for (std::size_t j = 0, i = 0, k = 1; j < n; ++j) {
        if (i < p.size() && p[i] == j) { ++i; continue; }
        x.set(k, j);
        for (std::size_t row = 0; row < p.size(); ++row)
            if (a.test(row, j)) x.set(k, p[row]);
        ++k;
    }
    return x;
}

// For a square input, reduce [A | I] and extract the right half.
inline std::optional<BinaryMatrix> binary_inverse(const BinaryMatrix& a) {
    const auto n = a.rows();
    assert(a.cols() == n);
    BinaryMatrix b(n, 2*n), x(n, n);
    for (std::size_t i = 0; i < n; ++i) {
        b.set(i, n+i);
        for (std::size_t j = 0; j < n; ++j)
            if (a.test(i, j)) b.set(i, j);
    }
    if (b.reduce(n).size() != n) return std::nullopt;
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j)
            if (b.test(i, n+j)) x.set(i, j);
    return x;
}
} // namespace cp
#endif
