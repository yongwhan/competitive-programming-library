// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstddef>
#include <deque>
#include <random>
#include <vector>

#include "data-structures/mo_algorithm.hpp"

namespace {

void test_mo_callbacks() {
    std::mt19937 rng(87213);
    for (std::size_t n = 0; n <= 80; ++n) {
        std::vector<cp::MoQuery> queries{{n, n}, {0, n}, {0, 0}, {0, n}};
        if (n > 1) {
            queries.push_back({n - 1, n});
            queries.push_back({0, 1});
        }
        for (int i = 0; i < 80; ++i) {
            const auto left = rng() % (n + 1);
            const auto right = left + rng() % (n - left + 1);
            queries.push_back({left, right});
        }

        std::deque<std::size_t> active;
        std::vector<bool> answered(queries.size());
        std::size_t directions = 0;
        cp::mo_algorithm(n, queries,
            [&](std::size_t i) { active.push_front(i); directions |= 1; },
            [&](std::size_t i) { active.push_back(i); directions |= 2; },
            [&](std::size_t i) {
                assert(!active.empty() && active.front() == i);
                active.pop_front();
                directions |= 4;
            },
            [&](std::size_t i) {
                assert(!active.empty() && active.back() == i);
                active.pop_back();
                directions |= 8;
            },
            [&](std::size_t id) {
                assert(!answered[id]);
                answered[id] = true;
                const auto [left, right] = queries[id];
                assert(active.size() == right - left);
                for (std::size_t i = 0; i < active.size(); ++i) {
                    assert(active[i] == left + i);
                }
            });
        for (const bool visited : answered) {
            assert(visited);
        }
        if (n > 20) {
            assert(directions == 15);
        }
    }

    const auto unreachable = [](std::size_t) { assert(false); };
    cp::mo_algorithm(17, {}, unreachable, unreachable, unreachable, unreachable, unreachable);
}

void test_mo_movement() {
    constexpr std::size_t n = 12000, q = 21000;
    std::mt19937 rng(7923);
    std::vector<cp::MoQuery> queries(q);
    for (auto& query : queries) {
        query.begin = rng() % (n + 1);
        query.end = query.begin + rng() % (n - query.begin + 1);
    }

    std::size_t moves = 0, count = 0;
    const auto add = [&](std::size_t) { ++moves; ++count; };
    const auto remove = [&](std::size_t) { assert(count != 0); ++moves; --count; };
    cp::mo_algorithm(n, queries, add, add, remove, remove, [&](std::size_t id) {
        assert(count == queries[id].end - queries[id].begin);
    });
    assert(moves < 4 * n * 145);
}

}  // namespace

int main() {
    test_mo_callbacks();
    test_mo_movement();
}
