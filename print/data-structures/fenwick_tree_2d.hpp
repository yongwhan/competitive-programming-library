// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FENWICK_TREE_2D_HPP
#define CP_PRINT_FENWICK_TREE_2D_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstdint>
#include <set>
#include <utility>
#include <vector>
#include "data-structures/dense_fenwick_tree_2d.hpp"

namespace cp {
using std::int64_t;
using std::pair;
using std::vector;

class FenwickTree2D {
public:
    using Coordinate = int64_t;
    using Point = pair<Coordinate,Coordinate>;

private:
    using I = Coordinate;
    std::set<Point> sites;
    vector<I> xs;
    DenseFenwick2D tree;

    static int rank(const vector<I>& a, I x) {
        return static_cast<int>(std::lower_bound(CP_ALL(a),x)-a.begin());
    }

public:
    explicit FenwickTree2D(vector<Point> points) : sites(CP_ALL(points)), tree(0,{}) {
        for (auto p : sites) if (xs.empty() || xs.back() != p.first) xs.push_back(p.first);
        vector<DenseFenwick2D::Site> rows;
        for (auto [x,y] : sites) rows.emplace_back(rank(xs,x),y);
        tree = DenseFenwick2D(int(xs.size()),rows);
    }

    bool add(I x, I y, I delta) {
        if (!sites.count({x,y})) return false;
        tree.add(rank(xs,x),y,delta);
        return true;
    }

    I prefix_sum(I x, I y) const {
        return tree.prefix_sum(rank(xs,x),y);
    }

    I rectangle_sum(I a, I b, I c, I d) const {
        return (prefix_sum(c,d)-prefix_sum(a,d))-(prefix_sum(c,b)-prefix_sum(a,b));
    }
};
} // namespace cp
#endif
