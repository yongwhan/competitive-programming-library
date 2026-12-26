// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

#include "data-structures/implicit_treap.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    using Key = std::pair<std::int64_t, std::size_t>;
    const Key identity{std::numeric_limits<std::int64_t>::max(),
                       std::numeric_limits<std::size_t>::max()};
    const auto minimum = [](const Key& a, const Key& b) { return std::min(a, b); };
    std::size_t count;
    while (std::cin >> count && count != 0) {
        std::vector<Key> input(count);
        for (std::size_t i = 0; i < count; ++i) {
            std::cin >> input[i].first;
            input[i].second = i;
        }

        cp::ImplicitTreap sequence(input, identity, minimum);
        std::vector<decltype(sequence)::NodeHandle> handles;
        handles.reserve(count);
        for (std::size_t i = 0; i < count; ++i) {
            handles.push_back(sequence.node_at(i));
        }
        std::sort(input.begin(), input.end());
        for (std::size_t sorted = 0; sorted < count; ++sorted) {
            const auto target = input[sorted];
            const auto position = sequence.position(handles[target.second]).value();
            if (sorted != 0) {
                std::cout << ' ';
            }
            std::cout << sorted + position + 1;

            // The smallest remaining key is the first one to end this prefix.
            auto remainder = sequence.split_by([&](const Key& prefix_minimum) {
                return target < prefix_minimum;
            });
            auto tail = remainder.split(1);
            sequence.reverse(0, sequence.size());
            sequence.merge(std::move(tail));
        }
        std::cout << '\n';
    }
}
