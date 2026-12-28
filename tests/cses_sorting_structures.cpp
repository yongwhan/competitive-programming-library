// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <vector>

#include "sorting-searching/interval_containment.hpp"
#include "sorting-searching/monotone_search.hpp"
#include "sorting-searching/ordered_updates.hpp"
#include "sorting-searching/scheduling.hpp"
#include "sorting-searching/sorted_greedy.hpp"
#include "sorting-searching/subarray_search.hpp"
#include "sorting-searching/sum_witnesses.hpp"

void test_sorted_greedy() {
    assert(cp::distinct_number_count({}) == 0);
    assert(cp::distinct_number_count({3, 1, 1, 3, 2}) == 3);
    assert(cp::match_with_tolerance({6, 5, 10}, {4, 11, 6}, 1) == 3);
    assert(cp::minimum_pair_groups({2, 4, 6, 7}, 8) == 3);
    assert(cp::minimum_absolute_deviation({-9, -5, 10, 11}) == 35);
    assert(cp::smallest_missing_subset_sum({1, 2, 8, 3}) == 7);
    assert(cp::minimum_decreasing_towers({4, 4, 3, 2, 2, 2}) == 3);
    assert(cp::distinct_value_subsequence_count<97>({1, 2, 1, 3}) == 11);
}

void test_ordered_updates() {
    cp::BudgetMultiset tickets({5, 5, 8});
    assert(!tickets.remove_at_most(4));
    assert(tickets.remove_at_most(5) == 5);
    assert(tickets.remove_at_most(6) == 5);
    assert(tickets.remove_at_most(10) == 8);
    assert(!tickets.remove_at_most(10));

    cp::LargestGapAfterInsert gaps(12);
    assert(gaps.insert(6) == 6);
    assert(gaps.insert(3) == 6);
    assert(gaps.insert(3) == 6);
    assert(gaps.insert(9) == 3);

    cp::CollectingRounds rounds({3, 1, 2});
    assert(rounds.rounds() == 2);
    assert(rounds.swap_positions(0, 2) == 2);
    assert(rounds.swap_positions(0, 1) == 1);
    assert(rounds.swap_positions(1, 1) == 1);
    assert((cp::josephus_elimination_order(7, 2) == std::vector<std::size_t>{3, 6, 2, 7, 5, 1, 4}));
    assert((cp::josephus_elimination_order(3, 0) == std::vector<std::size_t>{1, 2, 3}));
}

void test_scheduling() {
    assert(cp::maximum_half_open_overlap({{1, 2}, {2, 3}}) == 1);
    assert(cp::maximum_half_open_schedule({{1, 2}, {1, 2}, {2, 3}}, 1) == 2);
    assert(cp::maximum_half_open_schedule({{1, 2}, {1, 2}, {2, 3}}, 2) == 3);
    const auto schedule = cp::assign_closed_intervals({{1, 2}, {2, 3}, {3, 3}});
    assert(schedule.room_count == 2 && schedule.rooms[0] == schedule.rooms[2]);
    assert(schedule.rooms[0] != schedule.rooms[1]);
    assert(cp::maximum_deadline_reward({{4, 10}, {2, 1}}) == 3);
    assert(cp::two_reader_finish_time({2, 8, 3}) == 16);
    assert(cp::two_reader_finish_time({8, 7, 5}) == 20);
}

void test_interval_containment() {
    const auto counts = cp::count_interval_containments({{1, 5}, {1, 5}, {2, 5}, {1, 3}, {3, 6}});
    assert((counts.contains == std::vector<std::int64_t>{3, 3, 0, 0, 0}));
    assert((counts.contained_by == std::vector<std::int64_t>{1, 1, 2, 2, 0}));
    assert(cp::count_interval_containments({}).contains.empty());
}

void test_subarray_search() {
    const auto distinct = cp::all_distinct_subarrays({1, 2, 1, 3});
    assert(distinct.count == 8 && distinct.longest == 3);
    assert(cp::subarrays_at_most_distinct({1, 2, 1, 3}, 0) == 0);
    assert(cp::subarrays_at_most_distinct({1, 2, 1, 3}, 2) == 8);
    assert(cp::positive_subarrays_with_sum({5, 1, 2, 5}, 3) == 1);
    assert(cp::subarrays_with_sum({0, 5, -5, 0}, 0) == 6);
    assert(cp::divisible_subarray_count({-2, 2, 0}, 3) == 3);
    assert(cp::maximum_nonempty_subarray_sum({-8, -5, -6}) == -5);
    assert(cp::maximum_bounded_subarray_sum({-100, 1, 2, 3, 4, 5}, 1, 2) == 9);
    assert(cp::maximum_bounded_subarray_sum({-8, -5, -6}, 2, 2) == -11);
}

void test_monotone_search() {
    assert(cp::minimum_production_time({3, 2, 5}, 7) == 8);
    assert(cp::minimum_production_time({1'000'000'000}, 1'000'000'000) == 1'000'000'000'000'000'000);
    assert(cp::minimum_largest_partition_sum({9, 2, 3, 9}, 2) == 12);
    assert(cp::minimum_largest_partition_sum({0, 0, 0}, 3) == 0);
    assert((cp::nearest_previous_smaller({4, 4, 3, 3, 4, 4, 3}) ==
            std::vector<std::size_t>{0, 0, 0, 0, 4, 4, 0}));
}

void test_sum_witnesses() {
    assert(!cp::two_sum_indices({5}, 10));
    const auto two = cp::two_sum_indices({5, 5}, 10);
    assert(two && (*two)[0] != (*two)[1]);
    assert(cp::three_sum_indices({-4, 2, 9}, 7));
    assert(!cp::four_sum_indices({1, 2, 8, 8, 8}, 12));
    assert(cp::four_sum_indices({1, -1, 2, -2, 10}, 0));
}

int main() {
    test_sorted_greedy();
    test_ordered_updates();
    test_scheduling();
    test_interval_containment();
    test_subarray_search();
    test_monotone_search();
    test_sum_witnesses();
}
