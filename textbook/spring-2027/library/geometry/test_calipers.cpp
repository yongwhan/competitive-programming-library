// Stress test for calipers.h: rotating-calipers squared diameter vs the
// O(n^2) farthest pair, including degenerate inputs.
#include "calipers.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

static long long brute_diameter2(const std::vector<pt>& p) {
    long long best = 0;
    for (size_t i = 0; i < p.size(); i++)
        for (size_t j = i + 1; j < p.size(); j++)
            best = std::max(best, dist2(p[i], p[j]));
    return best;
}

static void check_witness(const std::vector<pt>& points) {
    auto result = farthest_pair(points);
    expect(result.squared == brute_diameter2(points), "witness distance is optimal");
    expect(std::find(points.begin(),points.end(),result.first) != points.end(), "first endpoint");
    expect(std::find(points.begin(),points.end(),result.second) != points.end(), "second endpoint");
    expect(dist2(result.first,result.second) == result.squared, "endpoints realize distance");
}

int main() {
    std::mt19937_64 rng(16180);
    for (int it = 0; it < 20000; it++) {
        long long R = (it % 3 == 0) ? 4 : 1000;
        int n = (int)(rng() % 40) + 1;
        std::vector<pt> p(n);
        for (auto& q : p) {
            q.x = (long long)(rng() % (2 * R + 1)) - R;
            q.y = (long long)(rng() % (2 * R + 1)) - R;
        }
        check_witness(p);
    }

    // structured degenerate inputs
    for (int it = 0; it < 2000; it++) {
        int n = (int)(rng() % 20) + 1;
        std::vector<pt> p;
        long long x0 = (long long)(rng() % 21) - 10, y0 = (long long)(rng() % 21) - 10;
        long long dx = (long long)(rng() % 7) - 3, dy = (long long)(rng() % 7) - 3;
        for (int i = 0; i < n; i++) p.push_back(pt(x0 + dx * (long long)(rng() % 8),
                                                   y0 + dy * (long long)(rng() % 8)));
        check_witness(p);
    }

    expect(diameter2({pt(5, 5)}) == 0, "single point");
    expect(diameter2({pt(0, 0), pt(3, 4)}) == 25, "two points");
    expect(diameter2({pt(2, 2), pt(2, 2), pt(2, 2)}) == 0, "identical points");

    const long long c = 1000000000;
    check_witness({{-c,-c},{c,-c},{c,c},{-c,c}});
    std::vector<pt> parabola;
    for (int x = -30000; x <= 30000; ++x) parabola.emplace_back(x,1LL*x*x);
    auto result = farthest_pair(parabola);
    expect(result.squared == 810000000900000000LL, "60001-vertex strict hull");
    std::printf("22000 oracle checks, wide rectangle and 60001-vertex hull passed\n");
    return 0;
}
