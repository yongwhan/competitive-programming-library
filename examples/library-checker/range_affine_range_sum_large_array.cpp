// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

namespace {
constexpr std::uint64_t mod = 998244353;
struct Affine { std::uint64_t scale, shift; };
struct Segment { std::uint64_t sum, length; };
struct Query {
    int type;
    std::size_t left, right;
    Affine action;
};
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<Query> queries(q);
    std::vector<std::size_t> coordinates{0, n};
    coordinates.reserve(2 * q + 2);
    for (auto& [type, left, right, action] : queries) {
        std::cin >> type >> left >> right;
        if (type == 0) std::cin >> action.scale >> action.shift;
        coordinates.push_back(left);
        coordinates.push_back(right);
    }

    std::sort(coordinates.begin(), coordinates.end());
    coordinates.erase(std::unique(coordinates.begin(), coordinates.end()), coordinates.end());
    const auto index = [&](std::size_t endpoint) {
        return static_cast<std::size_t>(std::lower_bound(coordinates.begin(), coordinates.end(), endpoint)
                                        - coordinates.begin());
    };
    std::vector<Segment> values(coordinates.size() - 1);
    for (std::size_t i = 0; i < values.size(); ++i) values[i] = {0, coordinates[i + 1] - coordinates[i]};
    const auto combine = [](Segment a, Segment b) {
        return Segment{(a.sum + b.sum) % mod, a.length + b.length};
    };
    const auto map = [](Affine action, Segment value, std::size_t) {
        return Segment{(action.scale * value.sum + action.shift * value.length) % mod, value.length};
    };
    const auto compose = [](Affine newer, Affine older) {
        return Affine{newer.scale * older.scale % mod, (newer.scale * older.shift + newer.shift) % mod};
    };
    cp::LazySegmentTree<Segment, Affine, decltype(combine), decltype(map), decltype(compose)>
        tree(values, Segment{0, 0}, combine, map, compose);
    for (const auto& [type, left, right, action] : queries) {
        if (type == 0) tree.apply(index(left), index(right), action);
        else std::cout << tree.fold(index(left), index(right)).sum << '\n';
    }
}
