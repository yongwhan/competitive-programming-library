// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/segment_tree.hpp"
#include "trees/heavy_light.hpp"
#include "trees/heavy_path_layout.hpp"

constexpr std::uint64_t modulus = 998244353;

struct AffineFunction {
    std::uint64_t multiply;
    std::uint64_t add;
};

AffineFunction compose(AffineFunction first, AffineFunction next) {
    return {next.multiply * first.multiply % modulus,
            (next.multiply * first.add + next.add) % modulus};
}

struct BothDirections {
    AffineFunction forward;
    AffineFunction backward;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    std::vector<AffineFunction> functions(vertices);
    for (auto& function : functions) {
        std::cin >> function.multiply >> function.add;
    }
    cp::AdjacencyList tree(vertices);
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    const cp::HeavyLight paths(tree, 0);
    std::vector<BothDirections> values(vertices);
    for (std::size_t i = 0; i < vertices; ++i) {
        values[paths.position(i)] = {functions[i], functions[i]};
    }
    const AffineFunction identity{1, 0};
    const auto combine = [](BothDirections left, BothDirections right) {
        return BothDirections{compose(left.forward, right.forward),
                              compose(right.backward, left.backward)};
    };
    cp::SegmentTree segments(values, BothDirections{identity, identity}, combine);
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t first;
        std::cin >> type >> first;
        if (type == 0) {
            AffineFunction function{};
            std::cin >> function.multiply >> function.add;
            segments.set(paths.position(first), {function, function});
        } else {
            std::size_t second;
            std::uint64_t input;
            std::cin >> second >> input;
            auto result = identity;
            paths.for_each_path_segment(first, second, false, [&](cp::HeavyLight::Segment segment) {
                const auto part = segments.fold(segment.begin, segment.end);
                result = compose(result, segment.reversed ? part.backward : part.forward);
            });
            std::cout << (result.multiply * input + result.add) % modulus << '\n';
        }
    }
}
