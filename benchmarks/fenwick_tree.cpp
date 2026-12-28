// SPDX-License-Identifier: MIT

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    using Clock = std::chrono::steady_clock;
    constexpr std::size_t count = 200'000;
    std::mt19937 random(530);
    std::vector<std::int64_t> values(count);
    for (auto& value : values) {
        value = random() % 5;
    }
    const auto total = std::accumulate(values.begin(), values.end(), std::int64_t{0});
    std::vector<std::int64_t> ranks(count);
    for (auto& rank : ranks) {
        rank = random() % total;
    }
    std::vector<std::size_t> positions(count);
    std::vector<std::size_t> reference(count);

    const auto start = Clock::now();
    const cp::FenwickTree linear(values);
    const auto linear_built = Clock::now();
    cp::FenwickTree incremental(count);
    for (std::size_t i = 0; i < count; ++i) {
        incremental.add(i, values[i]);
    }
    const auto incremental_built = Clock::now();
    for (std::size_t i = 0; i < count; ++i) {
        positions[i] = linear.find_by_order(ranks[i]).value();
    }
    const auto lifted = Clock::now();
    for (std::size_t i = 0; i < count; ++i) {
        std::size_t low = 0;
        std::size_t high = count;
        while (low < high) {
            const auto middle = low + (high - low) / 2;
            if (incremental.prefix_sum(middle + 1) <= ranks[i]) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }
        reference[i] = low;
    }
    const auto searched = Clock::now();

    const auto milliseconds = [](Clock::duration duration) {
        return std::chrono::duration<double, std::milli>(duration).count();
    };
    std::cout << "linear build " << milliseconds(linear_built - start)
              << " ms, repeated add " << milliseconds(incremental_built - linear_built)
              << " ms, rank selection " << milliseconds(lifted - incremental_built)
              << " ms, binary search on prefix_sum " << milliseconds(searched - lifted) << " ms\n";
    return !(positions == reference && linear.prefix_sum(count) == total
             && incremental.prefix_sum(count) == total);
}
