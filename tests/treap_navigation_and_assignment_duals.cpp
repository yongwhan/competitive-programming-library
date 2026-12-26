// SPDX-License-Identifier: MIT
#include "data-structures/implicit_treap.hpp"
#include "graphs/hungarian_assignment.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

void test_treap_navigation() {
    std::mt19937 rng(329);
    for (std::size_t trial = 0; trial < 25; ++trial) {
        constexpr std::size_t count = 35;
        std::vector<std::string> values(count);
        std::vector<std::size_t> order;
        for (std::size_t i = 0; i < count; ++i) {
            values[i] = static_cast<char>('a' + i % 5);
            order.push_back(i);
        }
        cp::ImplicitTreap sequence(values, std::string{}, std::plus<>{}, trial);
        std::vector<decltype(sequence)::NodeHandle> handles;
        for (std::size_t i = 0; i < count; ++i) {
            handles.push_back(sequence.node_at(i));
        }
        for (int step = 0; step < 130; ++step) {
            const auto begin = rng() % count;
            const auto end = begin + rng() % (count - begin + 1);
            sequence.reverse(begin, end);
            std::reverse(order.begin() + static_cast<std::ptrdiff_t>(begin),
                         order.begin() + static_cast<std::ptrdiff_t>(end));

            const auto cut = rng() % (count + 1);
            std::string expected;
            for (std::size_t i = 0; i < cut; ++i) {
                expected += values[order[i]];
            }
            auto suffix = sequence.split_by([&](const std::string& prefix) {
                return expected.compare(0, prefix.size(), prefix) == 0;
            });
            assert(sequence.size() == cut && suffix.size() == count - cut);
            for (std::size_t i = 0; i < count; ++i) {
                if (i < cut) {
                    assert(sequence.position(handles[order[i]]) == i);
                    assert(!suffix.position(handles[order[i]]));
                } else {
                    assert(suffix.position(handles[order[i]]) == i - cut);
                    assert(!sequence.position(handles[order[i]]));
                }
            }
            suffix.merge(std::move(sequence));
            sequence = std::move(suffix);
            std::rotate(order.begin(), order.begin() + static_cast<std::ptrdiff_t>(cut), order.end());
            for (std::size_t i = 0; i < count; ++i) {
                assert(sequence.position(handles[order[i]]) == i);
            }
        }
    }

    using Treap = cp::ImplicitTreap<int, std::plus<>>;
    Treap sequence({10, 20, 30}, 0, std::plus<>{});
    const auto erased = sequence.node_at(1);
    sequence.erase(1);
    sequence.insert(1, 99);
    assert(!sequence.position(erased));
    const auto survivor = sequence.node_at(0);
    auto copy = sequence;
    assert(!copy.position(survivor));
    Treap separate({7, 8}, 0, std::plus<>{});
    const auto foreign = separate.node_at(0);
    auto discarded = sequence.split(1);
    const auto dropped = discarded.node_at(0);
    discarded = Treap({}, 0, std::plus<>{});
    assert(!sequence.position(dropped));
    sequence.merge(std::move(separate));
    assert(sequence.position(survivor) == 0 && !sequence.position(foreign) && !separate.position(foreign));
    auto expired = Treap({1}, 0, std::plus<>{}).node_at(0);
    assert(!sequence.position(expired));
    assert(!sequence.position(Treap::NodeHandle{}));
}

void test_treap_navigation_at_scale() {
    constexpr std::size_t n = 100'000, block_size = 1'000;
    std::vector<std::size_t> values(n);
    for (std::size_t i = 0; i < n; ++i) {
        values[i] = i - i % block_size + (block_size - 1 - i % block_size);
    }
    const auto minimum = [](std::size_t a, std::size_t b) { return std::min(a, b); };
    cp::ImplicitTreap sequence(values, n, minimum);
    std::vector<decltype(sequence)::NodeHandle> by_value(n);
    for (std::size_t i = 0; i < n; ++i) {
        by_value[values[i]] = sequence.node_at(i);
    }

    for (std::size_t value = 0; value < n; ++value) {
        const auto expected = value % block_size == 0 ? block_size - 1 : 0;
        assert(sequence.position(by_value[value]) == expected);
        auto remainder = sequence.split_by([&](std::size_t prefix_minimum) {
            return prefix_minimum > value;
        });
        assert(sequence.size() == expected && remainder.position(by_value[value]) == 0);
        auto tail = remainder.split(1);
        sequence.reverse(0, sequence.size());
        sequence.merge(std::move(tail));
    }
    assert(sequence.size() == 0);
}

template <class Cost>
void check_certificate(const std::vector<std::vector<Cost>>& costs,
                       const cp::HungarianAssignmentResult<Cost>& result) {
    const auto rows = costs.size();
    assert(rows != 0);
    const auto columns = costs.front().size();
    assert(result.row_potential.size() == rows && result.column_potential.size() == columns);
    assert(result.column_for_row.size() == rows);
    std::vector<bool> used(columns);
    long double primal = 0, dual = 0;
    for (std::size_t r = 0; r < rows; ++r) {
        const auto assigned = result.column_for_row[r];
        assert(assigned < columns && !used[assigned]);
        used[assigned] = true;
        const auto left = static_cast<long double>(result.row_potential[r]);
        dual += left;
        primal += costs[r][assigned];
        for (std::size_t c = 0; c < columns; ++c) {
            const auto bound = left + result.column_potential[c];
            assert(bound <= costs[r][c]);
            if (assigned == c) {
                assert(bound == costs[r][c]);
            }
        }
    }
    for (std::size_t c = 0; c < columns; ++c) {
        assert(result.column_potential[c] <= 0);
        assert(used[c] || result.column_potential[c] == 0);
        dual += result.column_potential[c];
    }
    assert(primal == dual && result.cost == primal);
}

void test_hungarian_duals() {
    std::mt19937 rng(2215);
    for (std::size_t columns = 1; columns <= 9; ++columns) {
        for (int trial = 0; trial < 24; ++trial) {
            cp::BasicIncrementalHungarianAssignment<std::int32_t> integer(columns);
            cp::BasicIncrementalHungarianAssignment<double> floating(columns);
            assert(integer.result().row_potential.empty());
            assert(integer.result().column_potential == std::vector<std::int32_t>(columns));
            std::vector<std::vector<std::int32_t>> integers;
            std::vector<std::vector<double>> fractions;
            for (std::size_t r = 0; r < columns; ++r) {
                integers.emplace_back(columns);
                fractions.emplace_back(columns);
                for (std::size_t c = 0; c < columns; ++c) {
                    integers.back()[c] = static_cast<std::int32_t>(rng() % 81) - 40;
                    fractions.back()[c] = integers.back()[c] / 8.0;
                }
                integer.add_row(integers.back());
                floating.add_row(fractions.back());
                check_certificate(integers, integer.result());
                check_certificate(fractions, floating.result());
                assert(integer.result().cost / 8.0 == floating.result().cost);
            }
            check_certificate(integers, cp::hungarian_assignment(integers));
            check_certificate(fractions, cp::hungarian_assignment(fractions));
        }
    }
    const auto known = cp::hungarian_assignment({{4, 1, 4}, {2, 0, 5}});
    assert(known.cost == 3 && known.column_potential[1] < 0);

    cp::BasicIncrementalHungarianAssignment<float> finite(2);
    finite.add_row({1.0F, 2.0F});
    const auto before = finite.result();
    for (const auto invalid : {std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()}) {
        bool rejected = false;
        try {
            finite.add_row({invalid, 0.0F});
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        assert(rejected && finite.result().cost == before.cost);
        assert(finite.result().row_potential == before.row_potential);
        assert(finite.result().column_potential == before.column_potential);
    }
    finite.add_row({0.0F, 2.5F});
    assert(finite.result().cost == 2.0F);

    cp::BasicIncrementalHungarianAssignment<std::int16_t> narrow(2);
    const auto max = std::numeric_limits<std::int16_t>::max();
    narrow.add_row({max, max});
    bool overflow = false;
    try {
        narrow.add_row({max, max});
    } catch (const std::overflow_error&) {
        overflow = true;
    }
    assert(overflow && narrow.result().cost == max && narrow.result().row_potential.size() == 1);
    narrow.add_row({0, 0});
    assert(narrow.result().cost == max && narrow.result().row_potential.size() == 2);
}

void test_hungarian_duals_at_scale() {
    constexpr std::size_t n = 500;
    constexpr long double base = -1'000'000'000.0L;
    cp::BasicIncrementalHungarianAssignment<long double> solver(n);
    std::vector<std::vector<long double>> matrix;
    for (std::size_t row = 0; row < n; ++row) {
        matrix.emplace_back(n, -base);
        const auto first = row - row % 2;
        matrix.back()[first] = base;
        matrix.back()[first + 1] = base + (row % 2 == 0 ? 3 : 10);
        solver.add_row(matrix.back());
        assert(solver.result().cost == (row + 1) * base + 3 * ((row + 1) / 2));
        if ((row + 1) % 50 == 0) {
            check_certificate(matrix, solver.result());
        }
    }
    assert(solver.result().column_potential[0] < 0);
}

int main() {
    test_treap_navigation();
    test_treap_navigation_at_scale();
    test_hungarian_duals();
    test_hungarian_duals_at_scale();
}
