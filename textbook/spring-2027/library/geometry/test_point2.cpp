// Stress test for point2.h: orientation vs independent evaluation, and
// segment intersection vs an exact rational-parametrization reference,
// exhaustively on tiny coordinates and randomized on small ones.
#include "point2.h"

#include <algorithm>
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

// Reference on-segment test via coordinate parametrization (no cross helper).
static bool ref_on_seg(pt a, pt b, pt p) {
    if (a.x == b.x && a.y == b.y) return p.x == a.x && p.y == a.y;
    if (a.x != b.x) {
        if ((p.y - a.y) * (b.x - a.x) != (p.x - a.x) * (b.y - a.y)) return false;
        return (p.x - a.x) * (b.x - a.x) >= 0 && std::abs(p.x - a.x) <= std::abs(b.x - a.x);
    }
    return p.x == a.x && p.y >= std::min(a.y, b.y) && p.y <= std::max(a.y, b.y);
}

// Reference intersection: solve a + t(b-a) = c + s(d-c) with exact rationals
// (Cramer's rule, sign-normalized denominators); collinear case via interval
// overlap on the dominant axis.
static bool ref_seg_intersect(pt a, pt b, pt c, pt d) {
    long long den = (b.x - a.x) * (d.y - c.y) - (b.y - a.y) * (d.x - c.x);
    if (den != 0) {
        long long tn = (c.x - a.x) * (d.y - c.y) - (c.y - a.y) * (d.x - c.x);
        long long sn = (c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x);
        if (den < 0) { den = -den; tn = -tn; sn = -sn; }
        return 0 <= tn && tn <= den && 0 <= sn && sn <= den;
    }
    bool degab = (a.x == b.x && a.y == b.y), degcd = (c.x == d.x && c.y == d.y);
    if (degab && degcd) return a.x == c.x && a.y == c.y;
    if (degab) return ref_on_seg(c, d, a);
    if (degcd) return ref_on_seg(a, b, c);
    if ((c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x) != 0) return false;  // parallel
    if (a.x != b.x) {
        long long lo1 = std::min(a.x, b.x), hi1 = std::max(a.x, b.x);
        long long lo2 = std::min(c.x, d.x), hi2 = std::max(c.x, d.x);
        return std::max(lo1, lo2) <= std::min(hi1, hi2);
    }
    long long lo1 = std::min(a.y, b.y), hi1 = std::max(a.y, b.y);
    long long lo2 = std::min(c.y, d.y), hi2 = std::max(c.y, d.y);
    return std::max(lo1, lo2) <= std::min(hi1, hi2);
}

static void check_quad(pt a, pt b, pt c, pt d) {
    // orientation vs double-precision signed area (exact for these magnitudes)
    double s = (double)(b.x - a.x) * (double)(c.y - a.y) -
               (double)(b.y - a.y) * (double)(c.x - a.x);
    int ref_o = (s > 0) - (s < 0);
    expect(orientation(a, b, c) == ref_o, "orientation vs double area sign");

    expect(on_segment(a, b, c) == ref_on_seg(a, b, c), "on_segment vs reference");
    expect(seg_intersect(a, b, c, d) == ref_seg_intersect(a, b, c, d),
           "seg_intersect vs rational reference");
    // symmetry sanity
    expect(seg_intersect(a, b, c, d) == seg_intersect(c, d, a, b), "seg_intersect symmetric");
    expect(seg_intersect(a, b, c, d) == seg_intersect(b, a, d, c), "seg_intersect reversal");
}

int main() {
    // Exhaustive over all segment pairs with coordinates in [-2, 2]... too many
    // for all quadruples of points at range 2, so use range [-1,1] exhaustively
    // (81^2 segment pairs * ...): 9 points -> 9^4 = 6561 quadruples.
    for (int ai = 0; ai < 9; ai++)
        for (int bi = 0; bi < 9; bi++)
            for (int ci = 0; ci < 9; ci++)
                for (int di = 0; di < 9; di++) {
                    pt a(ai % 3 - 1, ai / 3 - 1), b(bi % 3 - 1, bi / 3 - 1);
                    pt c(ci % 3 - 1, ci / 3 - 1), d(di % 3 - 1, di / 3 - 1);
                    check_quad(a, b, c, d);
                }

    // Randomized on slightly larger coordinates (collision-rich range)
    std::mt19937_64 rng(4242);
    for (int it = 0; it < 400000; it++) {
        long long R = (it % 2 == 0) ? 4 : 12;
        auto rc = [&]() { return (long long)(rng() % (2 * R + 1)) - R; };
        check_quad(pt(rc(), rc()), pt(rc(), rc()), pt(rc(), rc()), pt(rc(), rc()));
    }

    std::printf("OK\n");
    return 0;
}
