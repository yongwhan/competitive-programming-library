// Stress test for convex_hull.h: membership of every input point (brute
// force), strict convexity, vertex provenance, and area vs an independent
// Jarvis gift-wrapping reference, on small random point sets.
#include "convex_hull.h"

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

// Independent reference: Jarvis march, returns |2 * hull area| (0 if the set
// is degenerate).
static long long jarvis_area2(std::vector<pt> p) {
    std::sort(p.begin(), p.end(),
              [](const pt& u, const pt& v) { return u.x < v.x || (u.x == v.x && u.y < v.y); });
    p.erase(std::unique(p.begin(), p.end()), p.end());
    int n = (int)p.size();
    if (n < 3) return 0;
    bool allcol = true;
    for (int i = 2; i < n && allcol; i++)
        if (orientation(p[0], p[1], p[i]) != 0) allcol = false;
    if (allcol) return 0;
    int start = 0;  // p is sorted, p[0] is the lowest-leftmost
    std::vector<int> hull;
    int cur = start;
    do {
        hull.push_back(cur);
        int nxt = (cur + 1) % n;
        for (int i = 0; i < n; i++) {
            int o = orientation(p[cur], p[nxt], p[i]);
            if (o < 0 || (o == 0 && dist2(p[cur], p[i]) > dist2(p[cur], p[nxt]))) nxt = i;
        }
        cur = nxt;
    } while (cur != start);
    long long s = 0;
    for (size_t i = 0; i < hull.size(); i++)
        s += cross(p[hull[i]], p[hull[(i + 1) % hull.size()]]);
    return std::abs(s);
}

static bool inside_or_on(const std::vector<pt>& h, const pt& q) {
    int m = (int)h.size();
    if (m == 0) return false;
    if (m == 1) return h[0] == q;
    if (m == 2) return on_segment(h[0], h[1], q);
    for (int i = 0; i < m; i++)
        if (cross(h[i], h[(i + 1) % m], q) < 0) return false;
    return true;
}

int main() {
    std::mt19937_64 rng(31415);
    for (int it = 0; it < 20000; it++) {
        long long R = (it % 3 == 0) ? 3 : 30;  // small range forces duplicates/collinear
        int n = (int)(rng() % 14);
        std::vector<pt> pts(n);
        for (auto& q : pts) {
            q.x = (long long)(rng() % (2 * R + 1)) - R;
            q.y = (long long)(rng() % (2 * R + 1)) - R;
        }

        std::vector<pt> h = convex_hull(pts);

        if (n == 0) { expect(h.empty(), "empty input -> empty hull"); continue; }
        expect(!h.empty(), "nonempty input -> nonempty hull");

        // hull vertices come from the input
        for (const pt& v : h)
            expect(std::find(pts.begin(), pts.end(), v) != pts.end(),
                   "hull vertex is an input point");
        // strict convexity (CCW) when size >= 3
        int m = (int)h.size();
        for (int i = 0; m >= 3 && i < m; i++)
            expect(cross(h[i], h[(i + 1) % m], h[(i + 2) % m]) > 0,
                   "hull strictly convex CCW");
        // brute-force membership of every input point
        for (const pt& q : pts)
            expect(inside_or_on(h, q), "every input point inside or on hull");
        // area vs independent Jarvis reference
        long long a2 = (m >= 3) ? area2(h) : 0;
        expect(a2 >= 0, "CCW hull area non-negative");
        expect(a2 == jarvis_area2(pts), "hull area vs Jarvis reference");

        // include_collinear variant: same area, vertices all on the boundary
        if (m >= 3) {
            std::vector<pt> hc = convex_hull(pts, true);
            expect(std::abs(area2(hc)) == a2, "collinear-inclusive hull same area");
            expect(hc.size() >= h.size(), "inclusive hull has at least as many vertices");
            for (const pt& v : hc) {
                bool onb = false;
                for (int i = 0; i < m && !onb; i++)
                    onb = on_segment(h[i], h[(i + 1) % m], v);
                expect(onb, "inclusive hull vertex on strict hull boundary");
            }
        }
    }
    std::printf("OK\n");
    return 0;
}
