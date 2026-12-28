// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"
#include "data-structures/prefix_fold.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;

    std::vector<std::vector<std::pair<std::size_t, std::size_t>>> queries(n);
    for (std::size_t i = 0; i < q; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        queries[a - 1].emplace_back(b, i);
    }

    const cp::PrefixFold original(values, std::int64_t{0}, std::plus<>{},
                                  [](auto prefix, auto whole) { return whole - prefix; });
    const auto assign = [](std::int64_t value, std::int64_t, std::size_t length) {
        return value * static_cast<std::int64_t>(length);
    };
    const auto latest = [](std::int64_t newer, std::int64_t) { return newer; };
    cp::LazySegmentTree<std::int64_t, std::int64_t, std::plus<>, decltype(assign), decltype(latest)>
        raised(values, 0, std::plus<>{}, assign, latest);
    std::vector<std::size_t> records;
    std::vector<std::int64_t> answers(q);
    for (auto left = n; left-- > 0;) {
        while (!records.empty() && values[records.back()] <= values[left]) records.pop_back();
        const auto stop = records.empty() ? n : records.back();
        // Extend the new running maximum up to the next strictly greater element.
        raised.apply(left, stop, values[left]);
        records.push_back(left);
        for (const auto& [end, id] : queries[left]) {
            answers[id] = raised.fold(left, end) - original.fold(left, end);
        }
    }
    for (auto answer : answers) std::cout << answer << '\n';
}
