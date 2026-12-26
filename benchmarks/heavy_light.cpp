// SPDX-License-Identifier: MIT
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "trees/heavy_light.hpp"

int main() {
    constexpr std::size_t count = (1u << 18) - 1;
    constexpr std::size_t queries = 250'000;
    cp::AdjacencyList tree(count);
    for (std::size_t i = 1; i < count; ++i) {
        const auto parent = (i - 1) / 2;
        tree[i].push_back(parent);
        tree[parent].push_back(i);
    }
    std::mt19937 rng(481);
    std::vector<std::pair<std::size_t, std::size_t>> pairs;
    std::uint64_t expected = 0;
    for (std::size_t i = 0; i < queries; ++i) {
        auto a = rng() % count;
        auto b = rng() % count;
        pairs.emplace_back(a, b);
        // In this complete binary tree, larger heap labels can climb first.
        ++expected;
        while (a != b) {
            if (a < b) {
                std::swap(a, b);
            }
            a = (a - 1) / 2;
            ++expected;
        }
    }

    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    const cp::HeavyLight paths(tree, 0);
    const auto built = Clock::now();
    std::uint64_t checksum = 0;
    for (const auto& [a, b] : pairs) {
        paths.for_each_path_segment(a, b, false, [&](cp::HeavyLight::Segment segment) {
            checksum += segment.end - segment.begin;
        });
    }
    const auto finished = Clock::now();
    const std::chrono::duration<double, std::milli> build = built - start;
    const std::chrono::duration<double, std::milli> query = finished - built;
    std::cout << count << " vertices, " << queries << " paths, checksum " << checksum
              << ", build " << build.count() << " ms, query " << query.count() << " ms\n";
    return checksum == expected ? 0 : 1;
}
