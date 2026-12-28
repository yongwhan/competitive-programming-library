#pragma once
// Dense matrix multiplication / fast exponentiation mod p.
// C++17, header-only, no I/O.
#include <cassert>
#include <vector>

namespace cplib {

struct Matrix {
    int n, m;
    long long mod;
    std::vector<std::vector<long long>> a;

    Matrix(int n_, int m_, long long mod_)
        : n(n_), m(m_), mod(mod_), a(n_, std::vector<long long>(m_, 0)) {}

    static Matrix identity(int k, long long mod_) {
        Matrix I(k, k, mod_);
        for (int i = 0; i < k; i++) I.a[i][i] = 1 % mod_;
        return I;
    }

    Matrix operator*(const Matrix& o) const {
        assert(m == o.n && mod == o.mod);
        Matrix r(n, o.m, mod);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < m; k++) {
                long long v = a[i][k];
                if (v == 0) continue;
                for (int j = 0; j < o.m; j++)
                    r.a[i][j] = (long long)((r.a[i][j] + (__int128)v * o.a[k][j]) % mod);
            }
        return r;
    }

    Matrix pow(long long e) const {
        assert(n == m && e >= 0);
        Matrix r = identity(n, mod), b = *this;
        while (e > 0) {
            if (e & 1) r = r * b;
            b = b * b;
            e >>= 1;
        }
        return r;
    }
};

}  // namespace cplib
