// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DENSE_FENWICK_TREE_2D_HPP
#define CP_PRINT_DENSE_FENWICK_TREE_2D_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
#include "data-structures/fenwick_tree.hpp"

namespace cp {
using std::lower_bound;
using std::sort;
using std::int64_t;
using std::pair;
using std::vector;

struct DenseFenwick2D {
    using I = int64_t;
    using Site = pair<int,I>;
    vector<vector<I>> y;
    vector<FT> ft;

    DenseFenwick2D(int n, const vector<Site>& sites) : y(n) {
        for (auto [i,v] : sites) for (; i < n; i |= i+1) y[i].push_back(v);
        for (auto& row : y) {
            sort(CP_ALL(row));
            ft.emplace_back(row.size());
        }
    }

    int rank(int i, I v) const {
        auto& row = y[i];
        return lower_bound(CP_ALL(row),v)-row.begin();
    }

    void add(int i, I v, I delta) {
        for (; i < int(y.size()); i |= i+1) ft[i].add(rank(i,v),delta);
    }

    I prefix_sum(int i, I v) const {
        I sum = 0;
        for (; i; i &= i-1) sum += ft[i-1].sum(rank(i-1,v));
        return sum;
    }
};
} // namespace cp
#endif
