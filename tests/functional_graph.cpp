// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

#include "graphs/functional_graph.hpp"

void test_functional_graph() {
    std::mt19937 random(9566);
    for (int n = 1; n <= 40; ++n) {
        for (int sample = 0; sample < 20; ++sample) {
            std::vector<int> successor(n);
            for (auto& v : successor) {
                v = static_cast<int>(random() % n);
            }
            const cp::FunctionalGraph graph(successor);
            for (int from = 0; from < n; ++from) {
                std::vector<int> seen(n, -1);
                std::vector<int> order;
                int v = from;
                while (seen[v] == -1) {
                    seen[v] = static_cast<int>(order.size());
                    order.push_back(v);
                    v = successor[v];
                }
                assert(graph.orbit_size(from) == static_cast<int>(order.size()));
                for (int to = 0; to < n; ++to) {
                    assert(graph.distance(from, to) == seen[to]);
                }
                for (std::uint64_t steps = 0; steps < 2 * order.size(); ++steps) {
                    const auto index = steps < order.size()
                        ? steps : seen[v] + (steps - seen[v]) % (order.size() - seen[v]);
                    assert(graph.jump(from, steps) == order[index]);
                }
                constexpr auto huge = std::numeric_limits<std::uint64_t>::max();
                const auto index = seen[v] + (huge - seen[v]) % (order.size() - seen[v]);
                assert(graph.jump(from, huge) == order[index]);
            }
        }
    }

    const int n = 200000;
    std::vector<int> chain(n);
    for (int v = 0; v < n; ++v) {
        chain[v] = v + 1;
    }
    chain.back() = n - 2;
    const cp::FunctionalGraph long_tail(chain);
    assert(long_tail.distance(0, n - 1) == n - 1);
    assert(long_tail.distance(n - 1, 0) == -1);
    assert(long_tail.jump(0, n - 3) == n - 3);
    assert(long_tail.jump(0, n + 1) == n - 1);
    assert(long_tail.orbit_size(0) == n);

    try {
        const cp::FunctionalGraph invalid({1});
        assert(false);
    } catch (const std::out_of_range&) {
    }
    const cp::FunctionalGraph empty({});
    try {
        empty.jump(0, 0);
        assert(false);
    } catch (const std::out_of_range&) {
    }
}

void test_tail_steps_while() {
    const cp::FunctionalGraph graph({1, 2, 3, 4, 2, 5});
    assert(graph.tail_steps_while(0, [](int v) { return v <= 1; }) == 1);
    assert(graph.tail_steps_while(0, [](int v) { return v <= 2; }) == 2);
    assert(graph.tail_steps_while(1, [](int) { return true; }) == 1);
    assert(graph.tail_steps_while(0, [](int) { return false; }) == 0);
    assert(graph.tail_steps_while(2, [](int) { return true; }) == 0);
    assert(graph.tail_steps_while(5, [](int) { return true; }) == 0);
}

int main() {
    test_functional_graph();
    test_tail_steps_while();
}
