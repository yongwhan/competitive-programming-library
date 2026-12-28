// Stress test for hull3d.h: surface area and volume (divergence theorem) vs
// brute-force hull-face enumeration on random small integer point sets in
// general position, plus degenerate-input guards.
#include "hull3d.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <set>
#include <vector>

using namespace cplib;

using V = P3<long long>;
using Vd = P3<double>;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

// exact: are the 4 points coplanar?
static bool coplanar(const V& a, const V& b, const V& c, const V& d) {
    return triple(b - a, c - a, d - a) == 0;
}

int main() {
    std::mt19937_64 rng(60466176);

    // Random general-position sets (no 4 coplanar => no 3 collinear, no dups)
    for (int it = 0; it < 400; it++) {
        int n = (int)(rng() % 5) + 4;  // 4..8
        std::vector<V> pts;
        while ((int)pts.size() < n) {
            pts.clear();
            for (int i = 0; i < n; i++)
                pts.push_back(V((long long)(rng() % 13) - 6, (long long)(rng() % 13) - 6,
                                (long long)(rng() % 13) - 6));
            bool ok = true;
            for (int a = 0; a < n && ok; a++)
                for (int b = a + 1; b < n && ok; b++)
                    for (int c = b + 1; c < n && ok; c++)
                        for (int d = c + 1; d < n && ok; d++)
                            if (coplanar(pts[a], pts[b], pts[c], pts[d])) ok = false;
            if (!ok) pts.clear();
        }

        std::vector<Vd> p(n);
        for (int i = 0; i < n; i++)
            p[i] = Vd((double)pts[i].x, (double)pts[i].y, (double)pts[i].z);

        auto faces = hull3d(p);
        expect(!faces.empty(), "non-degenerate set produces faces");

        // Brute force: a triple is a hull face iff all other points lie
        // strictly on one side of its plane (general position).
        double brute_area = 0, brute_vol = 0;
        int brute_faces = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                for (int k = j + 1; k < n; k++) {
                    V nrm = cross(pts[j] - pts[i], pts[k] - pts[i]);
                    bool pos = false, neg = false;
                    for (int m = 0; m < n; m++) {
                        if (m == i || m == j || m == k) continue;
                        long long s = dot(nrm, pts[m] - pts[i]);
                        if (s > 0) pos = true;
                        else if (s < 0) neg = true;
                    }
                    if (pos && neg) continue;  // not a hull face
                    brute_faces++;
                    brute_area += std::sqrt((double)norm2(nrm)) * 0.5;
                    long long six_vol = triple(pts[i], pts[j], pts[k]);
                    brute_vol += (pos ? -1.0 : 1.0) * (double)six_vol / 6.0;
                }

        double area = hull_surface_area(p, faces);
        double vol = hull_volume(p, faces);
        expect((int)faces.size() == brute_faces, "face count vs brute enumeration");
        expect(vol > 0, "volume positive (outward orientation)");
        expect(std::abs(vol - brute_vol) < 1e-6, "volume vs brute force");
        expect(std::abs(area - brute_area) < 1e-6, "surface area vs brute force");

        // every face must have all points on its non-positive side
        for (const Face3& f : faces) {
            V nrm = cross(pts[f.b] - pts[f.a], pts[f.c] - pts[f.a]);
            for (int m = 0; m < n; m++)
                expect(dot(nrm, pts[m] - pts[f.a]) <= 0, "outward face orientation");
        }
        // Euler: for a simplicial polytope, F = 2V - 4
        std::set<int> vs;
        for (const Face3& f : faces) { vs.insert(f.a); vs.insert(f.b); vs.insert(f.c); }
        expect((int)faces.size() == 2 * (int)vs.size() - 4, "Euler formula F = 2V - 4");
    }

    // Degenerate-input guards
    expect(hull3d({}).empty(), "empty input");
    expect(hull3d({Vd(1, 2, 3)}).empty(), "single point");
    expect(hull3d({Vd(0, 0, 0), Vd(1, 1, 1), Vd(2, 2, 2), Vd(3, 3, 3)}).empty(),
           "collinear points");
    {
        std::vector<Vd> plane;
        std::mt19937_64 r2(7);
        for (int i = 0; i < 12; i++)
            plane.push_back(Vd((double)(long long)(r2() % 9) - 4.0,
                               (double)(long long)(r2() % 9) - 4.0, 1.0));
        expect(hull3d(plane).empty(), "coplanar points");
    }
    {
        // unit cube (has coplanar quads on each side): area 6, volume 1
        std::vector<Vd> cube;
        for (int m = 0; m < 8; m++) cube.push_back(Vd(m & 1, (m >> 1) & 1, (m >> 2) & 1));
        cube.push_back(Vd(0, 0, 0));  // duplicate point
        cube.push_back(Vd(0.5, 0.5, 0.5));  // interior point
        auto faces = hull3d(cube);
        expect(std::abs(hull_volume(cube, faces) - 1.0) < 1e-9, "cube volume");
        expect(std::abs(hull_surface_area(cube, faces) - 6.0) < 1e-9, "cube surface area");
    }
    {
        // regular tetrahedron with duplicates
        std::vector<Vd> t = {Vd(0, 0, 0), Vd(2, 0, 0), Vd(0, 2, 0), Vd(0, 0, 2),
                             Vd(2, 0, 0), Vd(0, 0, 0)};
        auto faces = hull3d(t);
        expect(faces.size() == 4, "tetrahedron has 4 faces");
        expect(std::abs(hull_volume(t, faces) - 8.0 / 6.0) < 1e-9, "tetrahedron volume");
    }

    std::printf("OK\n");
    return 0;
}
