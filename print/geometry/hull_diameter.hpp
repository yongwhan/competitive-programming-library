// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HULL_DIAMETER_HPP
#define CP_PRINT_HULL_DIAMETER_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <utility>
#include <vector>
#include "geometry/integer_point.hpp"

namespace cp {
using std::int64_t;
using std::max;
using std::pair;
using std::size_t;
using std::vector;

inline pair<size_t,size_t> hull_diameter(const vector<Point>& h) {
    auto n = h.size();
    if (n < 2) return {};
    pair<int64_t,pair<size_t,size_t>> best{};
    auto check = [&](auto i, auto j) {
        best = max(best,{squared_distance(h[i],h[j]),{i,j}});
    };
    for (size_t i = 0, j = 1; i < n; ++i) {
        auto k = (i+1)%n;
        auto area = [&](auto q) { return orientation(h[i],h[k],h[q]); };
        auto q = (j+1)%n;
        while (area(q) > area(j)) {
            j = q;
            q = (j+1)%n;
        }
        for (auto p : {i,k}) {
            check(p,j);
            if (area(q) == area(j)) check(p,q);
        }
    }
    return best.second;
}
} // namespace cp
#endif
