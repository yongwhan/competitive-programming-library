#pragma once
#include <cassert>
#include <random>
#include <vector>

namespace cplib {

using ProductMatrix = std::vector<std::vector<long long>>;

// Square matrices of equal size; mod > 1. Signed entries are accepted.
// v must have one entry per column, each in [0, mod).
inline bool product_probe(const ProductMatrix& a, const ProductMatrix& b,
                          const ProductMatrix& c,
                          const std::vector<long long>& v, int mod) {
    auto apply = [&](const auto& matrix, const auto& x) {
        std::vector<long long> result(matrix.size());
        for (std::size_t i = 0; i < matrix.size(); ++i) {
            long long sum = 0;
            for (std::size_t j = 0; j < x.size(); ++j) {
                long long entry = matrix[i][j] % mod;
                sum = (sum + entry * x[j]) % mod;
            }
            result[i] = (sum + mod) % mod;
        }
        return result;
    };
    return apply(a, apply(b, v)) == apply(c, v);
}

// Checks equality modulo mod. Each trial uses a fresh binary vector.
template <class Generator>
bool verify_product(const ProductMatrix& a, const ProductMatrix& b,
                    const ProductMatrix& c, int mod, int trials,
                    Generator& generator) {
    assert(mod > 1 && trials > 0);
    std::uniform_int_distribution<int> bit(0, 1);
    std::vector<long long> v(a.size());
    for (int t = 0; t < trials; ++t) {
        for (auto& x : v) x = bit(generator);
        if (!product_probe(a, b, c, v, mod)) return false;
    }
    return true;
}

}  // namespace cplib
