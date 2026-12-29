// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "trees/link_cut_tree.hpp"

namespace {
struct Edge { std::size_t u, v, id; };
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    const auto capacity = std::min(m, n - 1);
    std::vector<Edge> slots(capacity);
    std::size_t allocated = 0;
    const auto maximum = [](std::uint64_t a, std::uint64_t b) { return std::max(a, b); };
    cp::LinkCutTree<std::uint64_t, decltype(maximum)> tree(
        std::vector<std::uint64_t>(n + capacity), 0, maximum);
    cp::DisjointSet connected(n);
    for (std::size_t id = 0; id < m; ++id) {
        std::size_t u, v;
        std::uint64_t weight;
        std::cin >> u >> v >> weight;
        if (u == v) {
            std::cout << id << '\n';
            continue;
        }

        std::size_t slot;
        if (connected.unite(u, v)) {
            slot = allocated++;
            std::cout << "-1\n";
        } else {
            const auto heaviest = *tree.path_fold(u, v);
            if ((heaviest >> 32) <= weight) {
                std::cout << id << '\n';
                continue;
            }
            slot = static_cast<std::uint32_t>(heaviest);
            const auto old = slots[slot];
            std::cout << old.id << '\n';
            tree.cut(old.u, n + slot);
            tree.cut(n + slot, old.v);
        }

        // Store each active edge as a weighted vertex and reuse replaced edge slots.
        slots[slot] = {u, v, id};
        tree.set(n + slot, (weight << 32) | slot);
        tree.link(u, n + slot);
        tree.link(n + slot, v);
    }
}
