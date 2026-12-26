// SPDX-License-Identifier: MIT
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "data-structures/range_add_sum.hpp"

int main() {
    constexpr std::size_t count = 200'000;
    constexpr std::size_t updates = 250'000;
    std::mt19937 rng(856);
    std::vector<std::pair<std::size_t, std::size_t>> ranges;
    ranges.reserve(updates);
    std::int64_t expected = 0;
    for (std::size_t i = 0; i < updates; ++i) {
        auto a = rng() % count;
        auto b = rng() % count;
        if (b < a) {
            std::swap(a, b);
        }
        ranges.emplace_back(a, b + 1);
        expected += static_cast<std::int64_t>(b + 1 - a);
    }
    cp::RangeAddSum tree(std::vector<std::int64_t>(count, 0));
    const auto start = std::chrono::steady_clock::now();
    std::int64_t checksum = 0;
    for (const auto& [begin, end] : ranges) {
        tree.add(begin, end, 1);
        checksum += tree.sum(begin, end);
    }
    const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
    std::cout << count << " elements, " << updates << " update/query pairs, checksum "
              << checksum << ", " << elapsed.count() << " ms\n";
    // Each update contributes every covered pair when the later update runs its query.
    // Verify the complete sequence of query answers through a difference-array sweep.
    std::vector<std::int64_t> difference(count + 1);
    for (const auto& [begin, end] : ranges) {
        ++difference[begin];
        --difference[end];
    }
    std::int64_t active = 0;
    std::int64_t combinations = 0;
    for (std::size_t i = 0; i < count; ++i) {
        active += difference[i];
        combinations += active * (active + 1) / 2;
    }
    return tree.sum(0, count) == expected && checksum == combinations ? 0 : 1;
}
