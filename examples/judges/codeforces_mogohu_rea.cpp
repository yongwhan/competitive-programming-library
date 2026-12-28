// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/minkowski_sum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::vector<cp::Point> sum{{0,0}};
    for (int i = 0; i < 3; ++i) {
        std::size_t n;
        if (!(std::cin >> n)) return 0;
        std::vector<cp::Point> city(n);
        for (auto& p : city) std::cin >> p.x >> p.y;
        sum = cp::minkowski_sum(std::move(sum),std::move(city));
    }
    // Three city coordinates add past the bound of the int64 predicate.
    auto turn = [](cp::Point a, cp::Point b, cp::Point c) {
        return __int128_t(b.x-a.x)*(c.y-a.y)-__int128_t(b.y-a.y)*(c.x-a.x);
    };
    auto contains = [&](cp::Point p) {
        if (turn(sum.front(),sum[1],p) < 0 || turn(sum.front(),sum.back(),p) > 0) return false;
        std::size_t l = 1, r = sum.size()-1;
        while (r-l > 1) {
            const auto mid = (l+r)/2;
            if (turn(sum.front(),sum[mid],p) >= 0) l = mid;
            else r = mid;
        }
        return turn(sum[l],sum[r],p) >= 0;
    };
    int queries;
    std::cin >> queries;
    while (queries--) {
        cp::Point p;
        std::cin >> p.x >> p.y;
        std::cout << (contains({3*p.x,3*p.y}) ? "YES\n" : "NO\n");
    }
}
