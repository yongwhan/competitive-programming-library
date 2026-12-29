// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/segment_tree.hpp"

namespace {
struct Affine {
    std::uint64_t scale, shift;
};

struct Query {
    int type;
    std::size_t first, second;
    std::uint64_t third;
};
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<Query> queries(q);
    std::vector<std::size_t> positions;
    for (auto& query : queries) {
        std::cin >> query.type >> query.first >> query.second >> query.third;
        if (query.type == 0) positions.push_back(query.first);
    }
    std::sort(positions.begin(), positions.end());
    positions.erase(std::unique(positions.begin(), positions.end()), positions.end());
    const auto index = [&](std::size_t position) {
        return static_cast<std::size_t>(std::lower_bound(positions.begin(), positions.end(), position) - positions.begin());
    };

    constexpr std::uint64_t modulus = 998244353;
    const auto combine = [](Affine first, Affine next) {
        return Affine{next.scale * first.scale % modulus, (next.scale * first.shift + next.shift) % modulus};
    };
    const Affine identity{1, 0};
    cp::SegmentTree tree(std::vector<Affine>(positions.size(), identity), identity, combine);
    for (const auto& query : queries) {
        if (query.type == 0) {
            tree.set(index(query.first), {query.second, query.third});
        } else {
            const auto f = tree.fold(index(query.first), index(query.second));
            std::cout << (f.scale * query.third + f.shift) % modulus << '\n';
        }
    }
}
