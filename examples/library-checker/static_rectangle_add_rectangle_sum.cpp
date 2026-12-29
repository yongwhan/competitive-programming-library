// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace {
constexpr std::int64_t mod = 998244353;
struct Corner { std::int64_t x, y, weight; };
struct SweepQuery { std::int64_t x, bottom, top; std::size_t id; int sign; };

std::int64_t residue(std::int64_t value) {
    return (value % mod + mod) % mod;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<Corner> corners;
    std::vector<std::int64_t> ys;
    corners.reserve(4 * n);
    ys.reserve(2 * n);
    for (std::size_t i = 0; i < n; ++i) {
        std::int64_t left, bottom, right, top, weight;
        std::cin >> left >> bottom >> right >> top >> weight;
        corners.push_back({left, bottom, weight});
        corners.push_back({right, bottom, -weight});
        corners.push_back({left, top, -weight});
        corners.push_back({right, top, weight});
        ys.push_back(bottom);
        ys.push_back(top);
    }
    std::vector<SweepQuery> queries;
    queries.reserve(2 * q);
    for (std::size_t i = 0; i < q; ++i) {
        std::int64_t left, bottom, right, top;
        std::cin >> left >> bottom >> right >> top;
        queries.push_back({left, bottom, top, i, -1});
        queries.push_back({right, bottom, top, i, 1});
    }

    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    const auto index = [&](std::int64_t y) {
        return static_cast<std::size_t>(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin());
    };
    const auto by_x = [](const auto& first, const auto& second) { return first.x < second.x; };
    std::sort(corners.begin(), corners.end(), by_x);
    std::sort(queries.begin(), queries.end(), by_x);

    std::array<cp::FenwickTree, 4> moments{cp::FenwickTree(ys.size()), cp::FenwickTree(ys.size()),
                                          cp::FenwickTree(ys.size()), cp::FenwickTree(ys.size())};
    const auto prefix = [&](std::int64_t x, std::int64_t y) {
        const auto position = index(y);
        const auto w = moments[0].prefix_sum(position) % mod;
        const auto wx = moments[1].prefix_sum(position) % mod;
        const auto wy = moments[2].prefix_sum(position) % mod;
        const auto wxy = moments[3].prefix_sum(position) % mod;
        // Each active corner (a,b) contributes w*(x-a)*(y-b).
        return residue(x * y % mod * w - y * wx - x * wy + wxy);
    };

    std::vector<std::int64_t> answers(q);
    std::size_t active = 0;
    for (const auto& [x, bottom, top, id, sign] : queries) {
        while (active < corners.size() && corners[active].x < x) {
            const auto [a, b, weight] = corners[active++];
            const auto position = index(b);
            moments[0].add(position, weight);
            moments[1].add(position, weight * a % mod);
            moments[2].add(position, weight * b % mod);
            moments[3].add(position, weight * a % mod * b % mod);
        }
        answers[id] = residue(answers[id] + sign * (prefix(x, top) - prefix(x, bottom)));
    }
    for (auto value : answers) std::cout << value << '\n';
}
