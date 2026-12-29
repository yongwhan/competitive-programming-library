// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"
#include "trees/centroid_decomposition.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    cp::AdjacencyList tree(n);
    for (std::size_t i = 1; i < n; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    struct Visit {
        std::size_t vertex, parent, depth;
    };
    std::vector<Visit> branch;
    std::vector<std::uint32_t> all, group;
    std::vector<std::int64_t> counts(n);
    const auto accumulate_pairs = [&](const std::vector<std::uint32_t>& frequency, int sign) {
        const auto squared = cp::convolve_bounded_nonnegative(frequency, frequency);
        for (std::size_t distance = 1; distance < std::min(n, squared.size()); ++distance) {
            counts[distance] += sign * static_cast<std::int64_t>(squared[distance]);
        }
    };

    cp::centroid_decomposition(tree, [&](std::size_t centroid, const std::vector<bool>& removed) {
        all.assign(1, 1);
        for (auto next : tree[centroid]) {
            if (removed[next]) continue;
            group.assign(1, 0);
            branch.clear();
            branch.push_back({next, centroid, 1});
            for (std::size_t i = 0; i < branch.size(); ++i) {
                const auto [vertex, parent, depth] = branch[i];
                if (group.size() <= depth) group.resize(depth + 1);
                ++group[depth];
                for (auto child : tree[vertex]) {
                    if (child != parent && !removed[child]) branch.push_back({child, vertex, depth + 1});
                }
            }
            if (all.size() < group.size()) all.resize(group.size());
            for (std::size_t depth = 1; depth < group.size(); ++depth) all[depth] += group[depth];
            // Same-branch pairs do not pass through this centroid.
            accumulate_pairs(group, -1);
        }
        if (all.size() > 1) accumulate_pairs(all, 1);
    });

    for (std::size_t distance = 1; distance < n; ++distance) {
        if (distance > 1) std::cout << ' ';
        std::cout << counts[distance] / 2;
    }
    std::cout << '\n';
}
