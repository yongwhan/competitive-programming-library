#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <vector>

#include "point2.h"

namespace cplib {

struct ClosestPair {
    long long squared;
    pt first, second;
};

// Coordinates in [-1e9, 1e9]. Distinct input entries may coincide.
inline std::optional<ClosestPair> closest_pair(std::vector<pt> points) {
    if (points.size() < 2) return std::nullopt;
    std::sort(points.begin(),points.end(),[](pt a,pt b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    auto dup = std::adjacent_find(points.begin(),points.end());
    if (dup != points.end()) return ClosestPair{0,*dup,*dup};

    auto by_y = [](pt a,pt b) {
        return a.y < b.y || (a.y == b.y && a.x < b.x);
    };
    std::vector<pt> buffer(points.size()), strip;
    strip.reserve(points.size());
    auto solve = [&](auto&& self, std::size_t lo, std::size_t hi) -> ClosestPair {
        ClosestPair best{std::numeric_limits<long long>::max(),{},{}};
        auto consider = [&](pt a,pt b) {
            long long square = dist2(a,b);
            if (square < best.squared) best = {square,a,b};
        };
        if (hi-lo <= 3) {
            for (std::size_t i = lo; i < hi; ++i)
                for (std::size_t j = i+1; j < hi; ++j)
                    consider(points[i],points[j]);
            std::sort(points.begin()+lo,points.begin()+hi,by_y);
            return best;
        }

        std::size_t mid = lo+(hi-lo)/2;
        long long split_x = points[mid].x;
        best = self(self,lo,mid);
        auto right = self(self,mid,hi);
        if (right.squared < best.squared) best = right;
        std::merge(points.begin()+lo,points.begin()+mid,
                   points.begin()+mid,points.begin()+hi,buffer.begin()+lo,by_y);
        std::copy(buffer.begin()+lo,buffer.begin()+hi,points.begin()+lo);

        strip.clear();
        for (std::size_t i = lo; i < hi; ++i) {
            long long dx = points[i].x-split_x;
            if (dx*dx < best.squared) strip.push_back(points[i]);
        }
        for (std::size_t i = 0; i < strip.size(); ++i)
            for (std::size_t j = i+1; j < strip.size(); ++j) {
                long long dy = strip[j].y-strip[i].y;
                if (dy*dy >= best.squared) break;
                consider(strip[i],strip[j]);
            }
        return best;
    };
    return solve(solve,0,points.size());
}

}  // namespace cplib
