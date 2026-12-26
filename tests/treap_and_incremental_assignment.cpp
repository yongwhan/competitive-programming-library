// SPDX-License-Identifier: MIT
#include "data-structures/implicit_treap.hpp"
#include "graphs/hungarian_assignment.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

void test_treap_split_merge() {
    std::mt19937 rng(491);
    for (std::size_t trial = 0; trial < 40; ++trial) {
        std::vector<std::string> model(30);
        for (auto& value : model) {
            value = static_cast<char>('a' + rng() % 26);
        }
        cp::ImplicitTreap treap(model, std::string{}, std::plus<>{}, trial);
        for (int step = 0; step < 160; ++step) {
            // Leave pending reversals on nodes that a later split may traverse.
            treap.reverse(0, model.size());
            std::reverse(model.begin(), model.end());
            const auto begin = rng() % (model.size() + 1);
            const auto end = begin + rng() % (model.size() - begin + 1);
            auto block = treap.split(begin);
            auto tail = block.split(end - begin);
            assert(treap.size() == begin && block.size() == end - begin && tail.size() == model.size() - end);
            assert(block.fold(0, block.size()) == std::accumulate(
                model.begin() + static_cast<std::ptrdiff_t>(begin),
                model.begin() + static_cast<std::ptrdiff_t>(end), std::string{}));

            if (step % 3 == 0) {
                // Copies keep their own roots and values even when made after a split.
                auto copy = block;
                copy.insert(0, "X");
                assert(copy.size() == block.size() + 1);
                assert(block.size() == end - begin);
            }
            treap.merge(std::move(tail));
            treap.merge(std::move(block));
            assert(tail.size() == 0 && block.size() == 0);
            std::rotate(model.begin() + static_cast<std::ptrdiff_t>(begin),
                        model.begin() + static_cast<std::ptrdiff_t>(end), model.end());
            assert(treap.fold(0, treap.size()) == std::accumulate(model.begin(), model.end(), std::string{}));
            assert(treap.to_vector() == model);
        }
    }

    struct Combine {
        bool use_xor;
        int operator()(int a, int b) const { return use_xor ? a ^ b : a + b; }
    };
    cp::ImplicitTreap receiver(std::vector<int>{1}, 0, Combine{false});
    cp::ImplicitTreap donor(std::vector<int>{2, 2}, 0, Combine{true});
    assert(donor.fold(0, 2) == 0);
    receiver.merge(std::move(donor));
    assert(receiver.fold(0, 3) == 5 && donor.size() == 0);
    donor.insert(0, 9);
    assert(donor.fold(0, 1) == 9);

    bool rejected = false;
    try {
        receiver.merge(std::move(receiver));
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected && receiver.size() == 3);

    // Replace and discard fragments while their siblings remain live.
    auto piece = receiver.split(1);
    auto independent = piece;
    independent.insert(0, 7);
    piece = receiver.split(0);
    assert(piece.to_vector() == std::vector<int>{1});
    assert((independent.to_vector() == std::vector<int>{7, 2, 2}));
    auto moved = std::move(piece);
    piece.insert(0, 4);
    assert(moved.fold(0, 1) == 1 && piece.fold(0, 1) == 4);
}

void test_treap_split_merge_at_scale() {
    constexpr std::size_t n = 200'000, operations = 200'000;
    std::vector<std::int64_t> values(n);
    std::iota(values.begin(), values.end(), std::int64_t{0});
    cp::ImplicitTreap treap(values, std::int64_t{0}, std::plus<>{});
    std::mt19937 rng(394);
    for (std::size_t i = 0; i < operations / 2; ++i) {
        const auto begin = rng() % (n - 1);
        const auto length = 1 + rng() % (n - begin - 1);
        auto block = treap.split(begin);
        auto tail = block.split(length);
        treap.merge(std::move(tail));
        treap.merge(std::move(block));
        assert(treap.fold(begin, begin + 1) == static_cast<std::int64_t>(begin + length));
        assert(treap.fold(n - 1, n) == static_cast<std::int64_t>(begin + length - 1));

        auto suffix = treap.split(n - length);
        auto after = treap.split(begin);
        treap.merge(std::move(suffix));
        treap.merge(std::move(after));
    }
    assert(treap.to_vector() == values);
}

std::int64_t check_prefix(const std::vector<std::vector<std::int64_t>>& matrix,
                          std::size_t columns, const cp::HungarianAssignment& result) {
    assert(result.column_for_row.size() == matrix.size());
    std::vector<bool> assigned(columns);
    std::int64_t sum = 0;
    for (std::size_t r = 0; r < matrix.size(); ++r) {
        const auto c = result.column_for_row[r];
        assert(c < columns && !assigned[c]);
        assigned[c] = true;
        sum += matrix[r][c];
    }
    assert(result.cost == sum);
    return sum;
}

void test_incremental_hungarian() {
    std::mt19937 rng(641);
    for (std::size_t columns = 1; columns <= 7; ++columns) {
        for (int trial = 0; trial < 16; ++trial) {
            cp::IncrementalHungarianAssignment solver(columns);
            std::vector<std::vector<std::int64_t>> matrix;
            assert(solver.result().cost == 0 && solver.result().column_for_row.empty());
            for (std::size_t row = 0; row < columns; ++row) {
                std::vector<std::int64_t> costs(columns);
                for (auto& cost : costs) {
                    cost = static_cast<std::int64_t>(rng() % 31) - 15;
                }
                matrix.push_back(costs);
                solver.add_row(std::move(costs));
                std::vector<std::size_t> order(columns);
                std::iota(order.begin(), order.end(), std::size_t{0});
                auto best = std::numeric_limits<std::int64_t>::max();
                do {
                    std::int64_t sum = 0;
                    for (std::size_t r = 0; r < matrix.size(); ++r) {
                        sum += matrix[r][order[r]];
                    }
                    best = std::min(best, sum);
                } while (std::next_permutation(order.begin(), order.end()));
                assert(check_prefix(matrix, columns, solver.result()) == best);
            }
        }
    }

    cp::IncrementalHungarianAssignment swap(3);
    swap.add_row({1, 3, 10});
    assert(swap.result().column_for_row[0] == 0);
    swap.add_row({0, 10, 10});
    assert(swap.result().cost == 3 && swap.result().column_for_row[0] == 1);
    assert(swap.result().column_for_row[1] == 0);

    constexpr auto high = std::numeric_limits<std::int64_t>::max();
    constexpr auto low = std::numeric_limits<std::int64_t>::min();
    cp::IncrementalHungarianAssignment rollback(2);
    rollback.add_row({high, high});
    const auto before = rollback.result();
    for (const auto& invalid : std::vector<std::vector<std::int64_t>>{{high, high}, {low, high}}) {
        bool rejected = false;
        try {
            rollback.add_row(invalid);
        } catch (const std::overflow_error&) {
            rejected = true;
        }
        assert(rejected);
        assert(rollback.result().cost == before.cost && rollback.result().column_for_row == before.column_for_row);
    }
    rollback.add_row({0, 0});
    assert(rollback.result().cost == high && rollback.result().column_for_row.size() == 2);
    bool rejected = false;
    try {
        rollback.add_row({1, 2});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected && rollback.result().cost == high);
    rejected = false;
    try {
        swap.add_row({3});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected && swap.result().column_for_row.size() == 2);
}

void test_incremental_hungarian_at_scale() {
    constexpr std::int64_t n = 500, base = -1'000'000'000;
    cp::IncrementalHungarianAssignment solver(n);
    for (std::int64_t row = 0; row < n; ++row) {
        std::vector<std::int64_t> costs(n);
        for (std::int64_t column = 0; column < n; ++column) {
            costs[column] = base + row + 2 * column;
        }
        solver.add_row(std::move(costs));
        const auto prefix = row + 1;
        const auto& result = solver.result();
        assert(result.column_for_row.size() == static_cast<std::size_t>(prefix));
        assert(result.cost == prefix * base + 3 * prefix * (prefix - 1) / 2);
        auto sorted = result.column_for_row;
        std::sort(sorted.begin(), sorted.end());
        for (std::size_t c = 0; c < sorted.size(); ++c) {
            assert(sorted[c] == c);
        }
    }
}

int main() {
    test_treap_split_merge();
    test_treap_split_merge_at_scale();
    test_incremental_hungarian();
    test_incremental_hungarian_at_scale();
}
