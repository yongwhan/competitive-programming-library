// Stress test for point3.h: exact algebraic identities over random integer
// vectors (anti-commutativity, orthogonality, Lagrange, triple-product
// symmetries, distributivity, BAC-CAB).
#include "point3.h"

#include <cstdio>
#include <cstdlib>
#include <random>

using namespace cplib;

using V = P3<long long>;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::mt19937_64 rng(2020);
    for (int it = 0; it < 200000; it++) {
        auto rc = [&]() { return (long long)(rng() % 201) - 100; };
        V a(rc(), rc(), rc()), b(rc(), rc(), rc()), c(rc(), rc(), rc());

        expect(dot(a, b) == dot(b, a), "dot symmetric");
        expect(cross(a, b) == cross(b, a) * -1, "cross anti-commutative");
        expect(cross(a, a) == V(0, 0, 0), "cross of parallel vectors is zero");
        expect(dot(cross(a, b), a) == 0 && dot(cross(a, b), b) == 0,
               "cross orthogonal to both operands");
        expect(norm2(cross(a, b)) == norm2(a) * norm2(b) - dot(a, b) * dot(a, b),
               "Lagrange identity");
        long long t = triple(a, b, c);
        expect(t == triple(b, c, a) && t == triple(c, a, b), "triple cyclic invariance");
        expect(triple(a, c, b) == -t, "triple swap negates");
        expect(triple(a, a, b) == 0, "degenerate triple is zero");
        expect(cross(a, b + c) == cross(a, b) + cross(a, c), "cross distributive");
        expect(cross(a, cross(b, c)) == b * dot(a, c) - c * dot(a, b), "BAC-CAB identity");
        // triple product as 3x3 determinant
        long long det = a.x * (b.y * c.z - b.z * c.y) - a.y * (b.x * c.z - b.z * c.x) +
                        a.z * (b.x * c.y - b.y * c.x);
        expect(t == det, "triple equals determinant");
    }
    std::printf("OK\n");
    return 0;
}
