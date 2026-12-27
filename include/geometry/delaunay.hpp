// SPDX-License-Identifier: MIT
#ifndef CP_DELAUNAY_HPP
#define CP_DELAUNAY_HPP
#include <algorithm>
#include <array>
#include <cstdint>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"

namespace cp {
struct Delaunay {
    std::vector<std::array<int, 2>> edges;
    std::vector<std::array<int, 3>> triangles;
};

namespace delaunay_detail {
class Mesh {
    struct Edge { int next, from; };
    const std::vector<Point>& p;
    std::vector<int> order, unused;
    std::vector<Edge> q;

    static int rot(int e) { return (e&~3) | ((e+1)&3); }
    int org(int e) const { return q[e].from; }
    int dst(int e) const { return org(e^2); }
    int next(int e) const { return q[e].next; }
    int prev(int e) const { return rot(next(rot(e))); }
    int left(int e) const { return prev(e^2); }
    auto side(int a, int b, int c) const { return orientation(p[a],p[b],p[c]); }
    bool inside(int a, int b, int c, int d) const {
        using Wide = __int128_t;
        auto norm = [&](int i) -> Wide {
            const auto x = p[i].x-p[d].x, y = p[i].y-p[d].y;
            return Wide(x)*x + Wide(y)*y;
        };
        return norm(a)*side(d,b,c) + norm(b)*side(d,c,a) + norm(c)*side(d,a,b) > 0;
    }
    int add(int a, int b) {
        int e = int(q.size());
        if (unused.empty()) q.resize(e+4);
        else { e = unused.back(); unused.pop_back(); }
        q[e] = {e,a}; q[e+1] = {e+3,-1};
        q[e+2] = {e+2,b}; q[e+3] = {e+1,-1};
        return e;
    }
    void splice(int a, int b) {
        std::swap(q[rot(next(a))].next,q[rot(next(b))].next);
        std::swap(q[a].next,q[b].next);
    }
    int join(int a, int b) {
        const int e = add(dst(a),org(b));
        splice(e,left(a));
        splice(e^2,b);
        return e;
    }
    void remove(int e) {
        splice(e,prev(e));
        splice(e^2,prev(e^2));
        q[e].from = q[e^2].from = -1;
        unused.push_back(e&~3);
    }

    std::pair<int,int> build(int l, int r) {
        if (r-l <= 3) {
            const int a = add(order[l],order[l+1]);
            if (r-l == 2) return {a,a^2};
            const int b = add(order[l+1],order[l+2]);
            splice(a^2,b);
            const auto turn = side(org(a),dst(a),dst(b));
            const int c = turn ? join(b,a) : 0;
            if (turn < 0) return {c^2,c};
            return {a,b^2};
        }
        const int mid = l+(r-l)/2;
        auto [lo,a] = build(l,mid);
        auto [b,hi] = build(mid,r);
        // Walk to the lower common tangent, then stitch upward.
        for (;;) {
            if (side(org(a),dst(a),org(b)) > 0) a = left(a);
            else if (side(org(b),dst(b),org(a)) < 0) b = next(b^2);
            else break;
        }
        int base = join(b^2,a);
        if (org(a) == org(lo)) lo = base^2;
        if (org(b) == org(hi)) hi = base;
        auto valid = [&](int e) { return side(dst(base),org(base),dst(e)) > 0; };
        for (;;) {
            int u = next(base^2), v = prev(base);
            if (valid(u)) while (inside(dst(base),org(base),dst(u),dst(next(u)))) {
                const int e = next(u);
                remove(u);
                u = e;
            }
            if (valid(v)) while (inside(dst(base),org(base),dst(v),dst(prev(v)))) {
                const int e = prev(v);
                remove(v);
                v = e;
            }
            if (!valid(u) && !valid(v)) return {lo,hi};
            if (!valid(u) || (valid(v) && inside(dst(u),org(u),org(v),dst(v))))
                base = join(v,base^2);
            else base = join(base^2,u^2);
        }
    }

public:
    explicit Mesh(const std::vector<Point>& points) : p(points), order(p.size()) {}

    Delaunay triangulate() {
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int a, int b) {
            return std::tie(p[a].x,p[a].y,a) < std::tie(p[b].x,p[b].y,b);
        });
        order.erase(std::unique(order.begin(),order.end(),[&](int a, int b) {
            return p[a] == p[b];
        }),order.end());
        Delaunay result;
        if (order.size() < 2) return result;
        build(0,int(order.size()));
        std::vector<bool> seen(q.size());
        for (int e = 0; e < int(q.size()); e += 2) if (org(e) >= 0) {
            if (!(e&2)) result.edges.push_back({org(e),dst(e)});
            if (seen[e]) continue;
            std::array<int,3> f{};
            int count = 0, k = e;
            do {
                if (count < 3) f[count] = org(k);
                ++count;
                seen[k] = true;
                k = left(k);
            } while (k != e);
            if (count == 3 && side(f[0],f[1],f[2]) > 0) result.triangles.push_back(f);
        }
        return result;
    }
};
} // namespace delaunay_detail

inline Delaunay delaunay_triangulation(const std::vector<Point>& p) {
    return delaunay_detail::Mesh(p).triangulate();
}
} // namespace cp
#endif
