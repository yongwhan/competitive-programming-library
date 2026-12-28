// Stress test for matrix.h: Fibonacci via matrix power vs naive iteration,
// associativity, and pow vs repeated multiplication.
#include "matrix.h"

#include <cstdio>
#include <cstdlib>
#include <random>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::mt19937_64 rng(777);
    const long long MOD = 1000000007LL;

    // Fibonacci: F(0)=0, F(1)=1. [[1,1],[1,0]]^n = [[F(n+1),F(n)],[F(n),F(n-1)]]
    const int NMAX = 3000;
    std::vector<long long> fib(NMAX + 1);
    fib[0] = 0; fib[1] = 1;
    for (int i = 2; i <= NMAX; i++) fib[i] = (fib[i - 1] + fib[i - 2]) % MOD;

    Matrix F(2, 2, MOD);
    F.a = {{1, 1}, {1, 0}};
    for (int it = 0; it < 300; it++) {
        int n = (int)(rng() % NMAX) + 1;
        Matrix Fn = F.pow(n);
        expect(Fn.a[0][1] == fib[n], "matrix power Fibonacci F(n)");
        expect(Fn.a[0][0] == fib[n + 1], "matrix power Fibonacci F(n+1)");
    }

    // Random matrices: associativity and pow vs repeated multiplication
    for (int it = 0; it < 200; it++) {
        int k = (int)(rng() % 4) + 1;
        long long mod = (long long)(rng() % 1000000000) + 2;
        auto rnd = [&](Matrix& M) {
            for (int i = 0; i < M.n; i++)
                for (int j = 0; j < M.m; j++) M.a[i][j] = (long long)(rng() % mod);
        };
        Matrix A(k, k, mod), B(k, k, mod), C(k, k, mod);
        rnd(A); rnd(B); rnd(C);
        Matrix L = (A * B) * C, R = A * (B * C);
        expect(L.a == R.a, "matrix multiplication associativity");

        int e = (int)(rng() % 8);
        Matrix P = A.pow(e), Q = Matrix::identity(k, mod);
        for (int i = 0; i < e; i++) Q = Q * A;
        expect(P.a == Q.a, "pow vs repeated multiplication");
    }

    std::printf("OK\n");
    return 0;
}
