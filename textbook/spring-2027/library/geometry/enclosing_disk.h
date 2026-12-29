#pragma once

#include <algorithm>
#include <boost/multiprecision/cpp_int.hpp>
#include <random>
#include <vector>

#include "point2.h"

namespace cplib {

using DiskInt = boost::multiprecision::int256_t;

// Center (x/d, y/d), squared radius r2/(d*d). d>0 for nonempty input.
struct EnclosingDisk {
    DiskInt x = 0, y = 0, d = 0, r2 = 0;

    bool contains(pt p) const {
        if (d == 0) return false;
        DiskInt dx = d*p.x-x, dy = d*p.y-y;
        return dx*dx+dy*dy <= r2;
    }
};

// Integral coordinates in [-1e9, 1e9]. The shuffle seed is supplied by the caller.
inline EnclosingDisk minimum_disk(std::vector<pt> points, std::mt19937_64& rng) {
    std::shuffle(points.begin(),points.end(),rng);
    auto diameter = [](pt a, pt b) -> EnclosingDisk {
        return {a.x+b.x,a.y+b.y,2,dist2(a,b)};
    };

    // Smallest disk for the prefix with a,b forced onto its boundary.
    auto two_fixed = [&](std::size_t count, pt a, pt b) {
        pt edge = b-a;
        // The center is midpoint + lambda * left_normal(edge) / 2.
        // Each constraint gives lambda*cross(edge,p-a) >= dot(p-a,p-b).
        DiskInt low_num = 0, low_den = 1, high_num = 0, high_den = 1;
        for (std::size_t i = 0; i < count; ++i) {
            pt u = points[i]-a, v = points[i]-b;
            long long coefficient = cross(edge,u);
            long long rhs = dot(u,v);
            if (coefficient > 0 && DiskInt(rhs)*low_den > low_num*coefficient) {
                low_num = rhs;
                low_den = coefficient;
            }
            if (coefficient < 0 && -DiskInt(rhs)*high_den < high_num*(-coefficient)) {
                high_num = -DiskInt(rhs);
                high_den = -coefficient;
            }
        }
        // Feasibility is guaranteed by the enclosing-prefix invariant.
        DiskInt num = low_num != 0 ? low_num : high_num;
        DiskInt den = low_num != 0 ? low_den : high_den;
        EnclosingDisk disk{den*(a.x+b.x)-num*edge.y,
                          den*(a.y+b.y)+num*edge.x, 2*den, 0};
        DiskInt dx = disk.d*a.x-disk.x, dy = disk.d*a.y-disk.y;
        disk.r2 = dx*dx+dy*dy;
        return disk;
    };
    EnclosingDisk disk;
    for (std::size_t i = 0; i < points.size(); ++i) if (!disk.contains(points[i])) {
        pt a = points[i];
        disk = diameter(a,a);
        for (std::size_t j = 0; j < i; ++j) if (!disk.contains(points[j])) {
            disk = two_fixed(j,a,points[j]);
        }
    }
    return disk;
}

}  // namespace cplib
