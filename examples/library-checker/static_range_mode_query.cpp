// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/mo_algorithm.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::uint32_t> values(n);
    for (auto& value : values) std::cin >> value;
    std::vector<cp::MoQuery> queries(q);
    for (auto& [left, right] : queries) std::cin >> left >> right;

    auto keys = values;
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    std::vector<std::size_t> ranks(n);
    for (std::size_t i = 0; i < n; ++i) {
        ranks[i] = static_cast<std::size_t>(std::lower_bound(keys.begin(), keys.end(), values[i]) - keys.begin());
    }

    // Each positive frequency has an intrusive list of keys with that frequency.
    const auto absent = keys.size();
    std::vector<std::size_t> frequency(keys.size()), previous(keys.size(), absent),
                             next(keys.size(), absent), head(n + 1, absent);
    std::size_t best = 0;
    const auto move = [&](std::size_t key, std::size_t count) {
        const auto old = frequency[key];
        if (old != 0) {
            if (previous[key] == absent) head[old] = next[key];
            else next[previous[key]] = next[key];
            if (next[key] != absent) previous[next[key]] = previous[key];
        }
        frequency[key] = count;
        if (count != 0) {
            previous[key] = absent;
            next[key] = head[count];
            if (head[count] != absent) previous[head[count]] = key;
            head[count] = key;
        }
        if (count > best) best = count;
        else if (head[best] == absent && best != 0) --best;
    };
    const auto add = [&](std::size_t position) {
        const auto key = ranks[position];
        move(key, frequency[key] + 1);
    };
    const auto remove = [&](std::size_t position) {
        const auto key = ranks[position];
        move(key, frequency[key] - 1);
    };

    std::vector<std::pair<std::uint32_t, std::size_t>> answers(q);
    cp::mo_algorithm(n, queries, add, add, remove, remove, [&](std::size_t id) {
        answers[id] = {keys[head[best]], best};
    });
    for (const auto& [value, count] : answers) std::cout << value << ' ' << count << '\n';
}
