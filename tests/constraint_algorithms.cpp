// SPDX-License-Identifier: MIT
#include "graphs/min_cost_flow.hpp"
#include "graphs/two_sat.hpp"
#include "graphs/solve_two_sat.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

void test_two_sat() {
    const cp::TwoSat empty(0);
    assert(cp::solve_two_sat(0, {})->empty());
    assert(empty.solve() && empty.solve()->empty());

    std::mt19937 rng(578);
    for (std::size_t count = 1; count <= 8; ++count) {
        for (int trial = 0; trial < 100; ++trial) {
            cp::TwoSat solver(count);
            std::vector<std::pair<cp::TwoSat::Literal, cp::TwoSat::Literal>> clauses;
            std::vector<std::pair<std::size_t,std::size_t>> encoded;
            const auto clause_count = rng() % 24;
            const auto literal = [&] { return cp::TwoSat::Literal{rng() % count, rng() % 2 != 0}; };
            for (std::size_t i = 0; i < clause_count; ++i) {
                const auto first = literal();
                const auto second = literal();
                solver.add_clause(first, second);
                clauses.emplace_back(first, second);
                encoded.emplace_back(2*first.variable+!first.value, 2*second.variable+!second.value);
            }

            const auto satisfies = [&](const auto& assignment) {
                for (const auto& [first, second] : clauses) {
                    if (assignment[first.variable] != first.value &&
                        assignment[second.variable] != second.value) {
                        return false;
                    }
                }
                return true;
            };
            bool possible = false;
            std::vector<bool> candidate(count);
            for (unsigned mask = 0; mask < (1u << count); ++mask) {
                for (std::size_t i = 0; i < count; ++i) {
                    candidate[i] = (mask & (1u << i)) != 0;
                }
                if (satisfies(candidate)) {
                    possible = true;
                    break;
                }
            }
            const auto batch = cp::solve_two_sat(count, encoded);
            assert(batch.has_value() == possible);
            if (batch) assert(satisfies(*batch));
            const auto answer = solver.solve();
            assert(answer.has_value() == possible);
            if (answer) {
                assert(satisfies(*answer));
            }
        }
    }
}

void test_deep_implications() {
    constexpr std::size_t count = 500'000;
    cp::TwoSat solver(count);
    for (std::size_t i = 1; i < count; ++i) {
        solver.add_clause(!cp::TwoSat::Literal{i - 1}, {i});
    }
    solver.force({0});
    const auto answer = solver.solve();
    assert(answer && answer->size() == count);
    assert(std::all_of(answer->begin(), answer->end(), [](bool value) { return value; }));
    solver.force({count - 1, false});
    assert(!solver.solve());
}

struct TestEdge {
    std::size_t from, to;
    std::int64_t lower, upper, cost;
};

void check_flow_solution(const cp::MinCostFlow::Result& result, const std::vector<TestEdge>& edges,
                         const std::vector<std::int64_t>& supply) {
    assert(result.flow.size() == edges.size());
    assert(result.potential.size() == supply.size());
    std::vector<std::int64_t> net(supply.size());
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto& edge = edges[i];
        const auto flow = result.flow[i];
        const auto reduced = edge.cost + result.potential[edge.from] - result.potential[edge.to];
        assert(edge.lower <= flow && flow <= edge.upper);
        assert(flow == edge.lower || reduced <= 0);
        assert(flow == edge.upper || reduced >= 0);
        net[edge.from] += flow;
        net[edge.to] -= flow;
    }
    assert(net == supply);
}

void test_min_cost_flow() {
    assert(cp::MinCostFlow(0).solve({}));
    assert(!cp::MinCostFlow(2).solve({1, 0}));
    assert(!cp::MinCostFlow(2).send_exact(0, 1, 1));
    cp::MinCostFlow reroute(6);
    reroute.add_arc(0, 1, 1, 0);
    reroute.add_arc(0, 2, 1, 0);
    reroute.add_arc(1, 3, 1, 0);
    reroute.add_arc(1, 4, 1, 2);
    reroute.add_arc(2, 3, 1, 1);
    reroute.add_arc(3, 5, 1, 0);
    reroute.add_arc(4, 5, 1, 0);
    const auto one = reroute.send_exact(0, 5, 1);
    const auto two = reroute.send_exact(0, 5, 2);
    assert(one && reroute.total_cost<std::int64_t>(*one) == 0);
    assert(two && reroute.total_cost<std::int64_t>(*two) == 3);

    cp::MinCostFlow overflow(2);
    overflow.add_arc(0, 1, 1, std::numeric_limits<std::int64_t>::max());
    bool rejected = false;
    try {
        overflow.send_exact(0, 1, 1);
    } catch (const std::overflow_error&) {
        rejected = true;
    }
    assert(rejected);

    std::mt19937 rng(42);
    for (int trial = 0; trial < 700; ++trial) {
        const auto vertices = 1 + rng() % 4;
        const auto count = rng() % 7;
        cp::MinCostFlow network(vertices);
        std::vector<TestEdge> edges;
        std::vector<std::int64_t> supply(vertices);
        for (std::size_t i = 0; i < count; ++i) {
            const auto from = rng() % vertices;
            const auto to = rng() % vertices;
            const auto lower = static_cast<int>(rng() % 5) - 2;
            const auto width = rng() % 4;
            const auto upper = lower + static_cast<int>(width);
            const auto cost = static_cast<int>(rng() % 11) - 5;
            const auto witness = lower + static_cast<int>(rng() % (width + 1));
            edges.push_back({from, to, lower, upper, cost});
            const auto arc = network.add_arc(from, to, lower, upper, cost);
            assert(arc == i);
            supply[from] += witness;
            supply[to] -= witness;
        }
        if (trial % 3 == 0) {
            ++supply.front();
            --supply.back();
        }

        std::optional<std::int64_t> expected;
        std::vector<std::int64_t> net(vertices);
        const auto enumerate = [&](const auto& self, std::size_t index, std::int64_t cost) -> void {
            if (index == edges.size()) {
                if (net == supply && (!expected || cost < *expected)) {
                    expected = cost;
                }
                return;
            }
            const auto& edge = edges[index];
            for (auto flow = edge.lower; flow <= edge.upper; ++flow) {
                net[edge.from] += flow;
                net[edge.to] -= flow;
                self(self, index + 1, cost + flow * edge.cost);
                net[edge.from] -= flow;
                net[edge.to] += flow;
            }
        };
        enumerate(enumerate, 0, 0);

        const auto result = network.solve(supply);
        assert(result.has_value() == expected.has_value());
        if (result) {
            check_flow_solution(*result, edges, supply);
            assert(network.total_cost<std::int64_t>(*result) == *expected);
        }
    }
}

void test_large_capacities() {
    constexpr std::size_t vertices = 100;
    constexpr std::size_t parallel = 10;
    constexpr std::int64_t capacity = 1'000'000'000;
    cp::MinCostFlow network(vertices);
    std::vector<TestEdge> edges;
    for (std::size_t from = 0; from < vertices; ++from) {
        for (std::size_t i = 0; i < parallel; ++i) {
            const auto to = from ^ 1;
            const auto cost = -capacity + static_cast<std::int64_t>(i);
            network.add_arc(from, to, -capacity, capacity, cost);
            edges.push_back({from, to, -capacity, capacity, cost});
        }
    }
    assert(edges.size() == 1'000);

    std::vector<std::int64_t> supply(vertices);
    supply[0] = capacity;
    supply[1] = -capacity;
    const auto result = network.solve(supply);
    assert(result);
    check_flow_solution(*result, edges, supply);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        // Every negative-cost arc saturates except the least valuable one from 1 to 0.
        assert(result->flow[i] == (i == 2 * parallel - 1 ? 0 : capacity));
    }
}

int main() {
    test_two_sat();
    test_deep_implications();
    test_min_cost_flow();
    test_large_capacities();
}
