// SPDX-License-Identifier: MIT

#include <chrono>
#include <cstddef>
#include <iostream>

#include "data-structures/disjoint_set.hpp"

int main() {
    constexpr std::size_t count = 1'000'000;
    cp::DisjointSet sets(count);
    const auto start = std::chrono::steady_clock::now();

    // Build one component using balanced merges, then query every element.
    for (std::size_t span = 1; span < count; span *= 2) {
        for (std::size_t left = 0; left + span < count; left += 2 * span) {
            sets.unite(left, left + span);
        }
    }
    std::size_t connected = 0;
    for (std::size_t element = 0; element < count; ++element) {
        connected += sets.connected(0, element);
    }

    const std::chrono::duration<double, std::milli> elapsed =
        std::chrono::steady_clock::now() - start;
    std::cout << connected << " connected elements in " << elapsed.count() << " ms\n";
    return connected == count ? 0 : 1;
}
