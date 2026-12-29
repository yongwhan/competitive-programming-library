// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"
#include "mathematics/modular_power.hpp"
#include "trees/heavy_path_layout.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;
struct Affine { std::uint64_t scale, shift; };
struct Aggregate { std::uint64_t sum, slopes; };
struct Edge { std::size_t u, v; Affine transform; };

Affine compose(Affine newer, Affine older) {
    return {newer.scale * older.scale % mod, (newer.scale * older.shift + newer.shift) % mod};
}

std::uint64_t apply(Affine action, std::uint64_t value) {
    return (action.scale * value + action.shift) % mod;
}

std::uint64_t subtract(std::uint64_t a, std::uint64_t b) {
    return (a + mod - b) % mod;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::uint64_t> values(n);
    for (auto& value : values) std::cin >> value;

    std::vector<std::vector<std::size_t>> tree(n);
    std::vector<Edge> edges(n - 1);
    for (auto& [u, v, transform] : edges) {
        std::cin >> u >> v >> transform.scale >> transform.shift;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    const cp::HeavyPathLayout layout(tree, 0);
    std::vector<Affine> transformations(n, Affine{1, 0});
    for (auto& edge : edges) {
        if (layout.parent(edge.u) == edge.v) std::swap(edge.u, edge.v);
        transformations[edge.v] = edge.transform;
    }
    std::vector<Aggregate> leaves(n);
    for (std::size_t i = 0; i < n; ++i) {
        const auto v = layout.vertex_at(i);
        if (v != 0) transformations[v] = compose(transformations[layout.parent(v)], transformations[v]);
        const auto transform = transformations[v];
        leaves[i] = {apply(transform, values[v]), transform.scale};
    }

    const auto combine = [](Aggregate a, Aggregate b) {
        return Aggregate{(a.sum + b.sum) % mod, (a.slopes + b.slopes) % mod};
    };
    const auto map = [](Affine action, Aggregate value, std::size_t length) {
        return Aggregate{(action.scale * value.sum + action.shift * length) % mod,
                         action.scale * value.slopes % mod};
    };
    cp::LazySegmentTree<Aggregate, Affine, decltype(combine), decltype(map), decltype(&compose)>
        sums(leaves, Aggregate{0, 0}, combine, map, compose);
    for (std::size_t i = 0; i < q; ++i) {
        int type;
        std::size_t index;
        std::cin >> type >> index;
        if (type == 0) {
            std::uint64_t replacement;
            std::cin >> replacement;
            const auto pos = layout.position(index);
            auto leaf = sums.fold(pos, pos + 1);
            leaf.sum = (leaf.sum + leaf.slopes * subtract(replacement, values[index])) % mod;
            sums.set(pos, leaf);
            values[index] = replacement;
        } else {
            Affine replacement;
            std::cin >> replacement.scale >> replacement.shift;
            auto& edge = edges[index];
            const auto [begin, end] = layout.subtree(edge.v);
            const auto leaf = sums.fold(begin, begin + 1);
            const auto old_offset = subtract(leaf.sum, leaf.slopes * values[edge.v] % mod);
            const auto inverse_scale = cp::modular_power<mod>(edge.transform.scale, mod - 2);
            const auto parent_scale = leaf.slopes * inverse_scale % mod;
            const auto parent_offset = subtract(old_offset, parent_scale * edge.transform.shift % mod);

            // Conjugate the edge replacement by the common root-path prefix.
            const auto scale = replacement.scale * inverse_scale % mod;
            const auto shift = subtract((parent_offset + parent_scale * replacement.shift) % mod,
                                        scale * old_offset % mod);
            sums.apply(begin, end, Affine{scale, shift});
            edge.transform = replacement;
        }
        std::cout << sums.all_fold().sum << '\n';
    }
}
