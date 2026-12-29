// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "trees/rerooting.hpp"

namespace {
constexpr std::uint64_t modulus = 998244353;

struct SubtreeSum {
    std::uint64_t sum = 0;
    std::size_t count = 0;
};
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint64_t> values(n);
    for (auto& value : values) std::cin >> value;

    std::vector<std::pair<std::size_t, std::size_t>> edges(n - 1);
    std::vector<std::pair<std::uint64_t, std::uint64_t>> affine(n - 1);
    std::vector<std::vector<std::size_t>> adjacent(n);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        auto& [a, b] = edges[id];
        auto& [scale, shift] = affine[id];
        std::cin >> a >> b >> scale >> shift;
        adjacent[a].push_back(id);
        adjacent[b].push_back(id);
    }

    // Orient every edge so the rerooting callback can find it from either direction.
    std::vector<std::size_t> parent(n, n), parent_edge(n), order{0};
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto vertex = order[i];
        for (auto id : adjacent[vertex]) {
            const auto [a, b] = edges[id];
            const auto child = a == vertex ? b : a;
            if (child == parent[vertex]) continue;
            parent[child] = vertex;
            parent_edge[child] = id;
            order.push_back(child);
        }
    }

    const auto result = cp::reroot_tree(
        n, edges, SubtreeSum{},
        [](const SubtreeSum& a, const SubtreeSum& b) {
            return SubtreeSum{(a.sum + b.sum) % modulus, a.count + b.count};
        },
        [&](std::size_t vertex, const SubtreeSum& branches) {
            return SubtreeSum{(branches.sum + values[vertex]) % modulus, branches.count + 1};
        },
        [&](const SubtreeSum& branch, std::size_t from, std::size_t to) {
            const auto id = parent[from] == to ? parent_edge[from] : parent_edge[to];
            const auto [scale, shift] = affine[id];
            return SubtreeSum{(scale * branch.sum + shift * branch.count) % modulus, branch.count};
        });
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << result[i].sum << (i + 1 == n ? '\n' : ' ');
    }
}
