// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FENWICK_TREE_2D_HPP
#define CP_PRINT_FENWICK_TREE_2D_HPP
#include <algorithm>
#include <cstdint>
#include <set>
#include <utility>
#include <vector>
#include "data-structures/fenwick_tree.hpp"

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
    vector<vector<I>> ys;
    vector<FT> tree;

    static int rank(const vector<I>& a, I x) {
        return static_cast<int>(std::lower_bound(a.begin(),a.end(),x)-a.begin());
    }

public:
    explicit FenwickTree2D(const vector<Point>& points) : sites(points.begin(),points.end()) {
        for (const auto& p : sites) if (xs.empty() || xs.back() != p.first) xs.push_back(p.first);
        ys.resize(xs.size());
        for (auto [x,y] : sites)
            for (int i = rank(xs,x); i < static_cast<int>(xs.size()); i |= i+1) ys[i].push_back(y);
        for (auto& row : ys) {
            std::sort(row.begin(),row.end());
            row.erase(std::unique(row.begin(),row.end()),row.end());
            tree.emplace_back(row.size());
        }
    }

    bool add(I x, I y, I delta) {
        if (!sites.count({x,y})) return false;
        for (int i = rank(xs,x); i < static_cast<int>(xs.size()); i |= i+1)
            tree[i].add(rank(ys[i],y),delta);
        return true;
    }

    I prefix_sum(I x, I y) const {
        I sum = 0;
        for (int i = rank(xs,x); i; i &= i-1) sum += tree[i-1].sum(rank(ys[i-1],y));
        return sum;
    }

    I rectangle_sum(I a, I b, I c, I d) const {
        return (prefix_sum(c,d)-prefix_sum(a,d))-(prefix_sum(c,b)-prefix_sum(a,b));
    }
};
} // namespace cp
#endif
