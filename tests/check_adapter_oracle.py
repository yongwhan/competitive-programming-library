#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check selected standalone submissions against small independent models."""

import argparse
from collections import deque
from functools import lru_cache, partial
from itertools import combinations
from pathlib import Path
import random
import subprocess

from adapter_oracles import arrays, cses_additional_i, cses_additional_ii, cses_advanced, cses_advanced_graph, cses_bitwise, cses_construction, cses_counting, cses_dp, cses_graphs, cses_interactive, cses_intro, cses_ranges, cses_sorting, cses_windows, geometry, graphs, mathematics, strings, trees

from adapter_oracles.common import save_failure


def make_graph(rng, directed):
    count = rng.randrange(2, 9)
    candidates = [(a, b) for a in range(1, count + 1) for b in range(1, count + 1)
                  if (a != b if directed else a < b)]
    density = rng.random()
    edges = [(a, b) for a, b in candidates if rng.random() < density]
    rng.shuffle(edges)
    return count, edges


def shortest_path(count, edges):
    missing = count + 1
    distance = [[missing] * count for _ in range(count)]
    for i in range(count):
        distance[i][i] = 0
    for a, b in edges:
        distance[a - 1][b - 1] = distance[b - 1][a - 1] = 1
    for k in range(count):
        for i in range(count):
            for j in range(count):
                distance[i][j] = min(distance[i][j], distance[i][k] + distance[k][j])
    return None if distance[0][-1] == missing else distance[0][-1]


def minimum_cut(count, edges, directed):
    def capacity(mask):
        def selected(vertex):
            return (mask >> (vertex - 1)) & 1
        if directed:
            return sum(selected(a) and not selected(b) for a, b in edges)
        return sum(selected(a) != selected(b) for a, b in edges)

    return min(capacity(mask) for mask in range(1, 1 << (count - 1), 2))


def check_path(path, count, available):
    assert path and path[0] == 1 and path[-1] == count, "wrong path endpoints"
    assert len(set(path)) == len(path), "path repeats a vertex"
    for edge in zip(path, path[1:]):
        assert edge in available, f"missing or reused arc {edge}"
        available.remove(edge)


def routes(count, edges, output):
    tokens = list(map(int, output.split()))
    assert tokens, "missing route count"
    assert tokens[0] == minimum_cut(count, edges, True), "wrong maximum route count"
    available = set(edges)
    cursor = 1
    for _ in range(tokens[0]):
        assert cursor < len(tokens), "missing path length"
        size = tokens[cursor]
        end = cursor + 1 + size
        assert 2 <= size <= count and end <= len(tokens), "invalid path length"
        check_path(tokens[cursor + 1:end], count, available)
        cursor = end
    assert cursor == len(tokens), "extra output"


def chase(count, edges, output):
    tokens = list(map(int, output.split()))
    assert tokens, "missing cut size"
    size = tokens[0]
    assert size == minimum_cut(count, edges, False), "wrong minimum cut size"
    assert len(tokens) == 1 + 2 * size, "wrong edge count"
    remaining = set(edges)
    for i in range(1, len(tokens), 2):
        edge = tuple(sorted(tokens[i:i + 2]))
        assert edge in remaining, f"missing or repeated edge {edge}"
        remaining.remove(edge)
    assert shortest_path(count, remaining) is None, "reported edges do not separate endpoints"


def message(count, edges, output):
    length = shortest_path(count, edges)
    tokens = output.split()
    if length is None:
        assert tokens == ["IMPOSSIBLE"], "reported a path in a disconnected graph"
        return
    assert tokens and int(tokens[0]) == len(tokens) - 1 == length + 1, "wrong shortest route length"
    check_path(list(map(int, tokens[1:])), count, set(edges) | {(b, a) for a, b in edges})


def interval_merge(values):
    @lru_cache(None)
    def cost(begin, end):
        if end - begin < 2:
            return 0
        return sum(values[begin:end]) + min(cost(begin, k) + cost(k, end)
                                           for k in range(begin + 1, end))

    return cost(0, len(values))


def partition(values, groups):
    return min(sum(sum(values[a:b]) ** 2
                   for a, b in zip((0, *cuts), (*cuts, len(values))))
               for cuts in combinations(range(1, len(values)), groups - 1))


def steiner_case(rng):
    count = rng.randrange(1, 32)
    tree = [[] for _ in range(count)]
    edges = [(rng.randrange(v), v) for v in range(1, count)]
    for a, b in edges:
        tree[a].append(b)
        tree[b].append(a)
    terminals = sorted(rng.sample(range(count), rng.randrange(1, count + 1)))
    selected = set(terminals)
    degrees = list(map(len, tree))
    leaves = deque(v for v in range(count) if degrees[v] == 1 and v not in selected)
    remaining = count
    while leaves:
        leaf = leaves.popleft()
        remaining -= 1
        degrees[leaf] = 0
        for other in tree[leaf]:
            if degrees[other] > 0:
                degrees[other] -= 1
                if degrees[other] == 1 and other not in selected:
                    leaves.append(other)

    rng.shuffle(edges)
    data = f"{count} {len(terminals)}\n"
    data += "".join(f"{a + 1} {b + 1}\n" for a, b in edges)
    data += " ".join(str(v + 1) for v in terminals) + "\n"
    return data, [remaining]


GENERATORS = {
    "aoj_convex_polygon_queries": geometry.aoj_convex_polygon_queries,
    "aoj_line_circle_intersection": geometry.aoj_line_circle_intersection,
    "aoj_segment_distance": geometry.aoj_segment_distance,
    "atcoder_crystal_switches": graphs.atcoder_crystal_switches,
    "atcoder_dp_flowers": arrays.atcoder_dp_flowers,
    "codeforces_prefixes_and_suffixes": strings.codeforces_prefixes_and_suffixes,
    "codeforces_sereja_and_brackets": strings.codeforces_sereja_and_brackets,
    "kattis_shortestpath3": graphs.kattis_shortestpath3,
    "kattis_turbo": arrays.kattis_turbo,
    "atcoder_decayed_bridges": graphs.atcoder_decayed_bridges,
    "atcoder_dp_subtree": trees.atcoder_dp_subtree,
    "atcoder_minimum_steiner_tree": lambda rng, _: steiner_case(rng),
    "atcoder_peddler": graphs.peddler,
    "atcoder_segment_tree": arrays.atcoder_segment_tree,
    "aoj_closest_points": geometry.aoj_closest_points,
    "atcoder_wizard_in_maze": graphs.atcoder_wizard_in_maze,
    "combinations": arrays.combinations_case,
    "course_schedule": graphs.course_schedule,
    "cses_all_manhattan_distances": lambda rng, i: geometry.cses_manhattan_distances(rng, i, maximum=False),
    "cses_all_palindromes": strings.all_palindromes,
    "cses_another_game": mathematics.another_game,
    "cses_binomial_coefficients": mathematics.binomial_coefficients,
    "cses_bracket_sequences_i": mathematics.bracket_sequences_i,
    "cses_bracket_sequences_ii": mathematics.bracket_sequences_ii,
    "cses_candy_lottery": mathematics.candy_lottery,
    "cses_christmas_party": mathematics.christmas_party,
    "cses_common_divisors": mathematics.common_divisors,
    "cses_counting_coprime_pairs": mathematics.counting_coprime_pairs,
    "cses_counting_grids": mathematics.counting_grids,
    "cses_counting_necklaces": mathematics.counting_necklaces,
    "cses_creating_strings_ii": mathematics.creating_strings_ii,
    "cses_dice_probability": mathematics.dice_probability,
    "cses_distributing_apples": mathematics.distributing_apples,
    "cses_divisor_analysis": mathematics.divisor_analysis,
    "cses_exponentiation": mathematics.exponentiation,
    "cses_exponentiation_ii": mathematics.exponentiation_ii,
    "cses_fibonacci_numbers": mathematics.fibonacci_numbers,
    "cses_graph_paths_ii": mathematics.graph_paths_ii,
    "cses_grundys_game": mathematics.grundys_game,
    "cses_inversion_probability": mathematics.inversion_probability,
    "cses_josephus_queries": mathematics.josephus_queries,
    "cses_moving_robots": mathematics.moving_robots,
    "cses_next_prime": mathematics.next_prime,
    "cses_nim_game_i": mathematics.nim_game_i,
    "cses_nim_game_ii": mathematics.nim_game_ii,
    "cses_permutation_order": mathematics.permutation_order,
    "cses_permutation_rounds": mathematics.permutation_rounds,
    "cses_prime_multiples": mathematics.prime_multiples,
    "cses_stair_game": mathematics.stair_game,
    "cses_stick_game": mathematics.stick_game,
    "cses_sum_of_divisors": mathematics.sum_of_divisors,
    "cses_sum_of_four_squares": mathematics.sum_of_four_squares,
    "cses_system_of_linear_equations": mathematics.system_of_linear_equations,
    "cses_throwing_dice": mathematics.throwing_dice,
    "cses_triangle_number_sums": mathematics.triangle_number_sums,
    "cses_array_description": cses_dp.array_description,
    "cses_coin_combinations_i": cses_dp.coin_combinations_i,
    "cses_coin_combinations_ii": cses_dp.coin_combinations_ii,
    "cses_counting_numbers": cses_dp.counting_numbers,
    "cses_counting_tilings": cses_dp.counting_tilings,
    "cses_counting_towers": cses_dp.counting_towers,
    "cses_dice_combinations": cses_dp.dice_combinations,
    "cses_elevator_rides": cses_dp.elevator_rides,
    "cses_grid_paths_i": cses_dp.grid_paths_i,
    "cses_increasing_subsequence": cses_dp.increasing_subsequence,
    "cses_increasing_subsequence_ii": cses_dp.increasing_subsequence_ii,
    "cses_longest_common_subsequence": cses_dp.longest_common_subsequence,
    "cses_minimal_grid_path": cses_dp.minimal_grid_path,
    "cses_money_sums": cses_dp.money_sums,
    "cses_mountain_range": cses_dp.mountain_range,
    "cses_projects": cses_dp.projects,
    "cses_rectangle_cutting": cses_dp.rectangle_cutting,
    "cses_removal_game": cses_dp.removal_game,
    "cses_removing_digits": cses_dp.removing_digits,
    "cses_two_sets_ii": cses_dp.two_sets_ii,
    "cses_apartments": cses_sorting.apartments,
    "cses_array_division": cses_sorting.array_division,
    "cses_collecting_numbers": cses_sorting.collecting_numbers,
    "cses_collecting_numbers_ii": cses_sorting.collecting_numbers_ii,
    "cses_concert_tickets": cses_sorting.concert_tickets,
    "cses_distinct_numbers": cses_sorting.distinct_numbers,
    "cses_distinct_values_subarrays": cses_sorting.distinct_values_subarrays,
    "cses_distinct_values_subarrays_ii": cses_sorting.distinct_values_subarrays_ii,
    "cses_distinct_values_subsequences": cses_sorting.distinct_values_subsequences,
    "cses_factory_machines": cses_sorting.factory_machines,
    "cses_ferris_wheel": cses_sorting.ferris_wheel,
    "cses_josephus_problem_i": cses_sorting.josephus_problem_i,
    "cses_josephus_problem_ii": cses_sorting.josephus_problem_ii,
    "cses_maximum_subarray_sum": cses_sorting.maximum_subarray_sum,
    "cses_maximum_subarray_sum_ii": cses_sorting.maximum_subarray_sum_ii,
    "cses_missing_coin_sum": cses_sorting.missing_coin_sum,
    "cses_movie_festival": cses_sorting.movie_festival,
    "cses_movie_festival_ii": cses_sorting.movie_festival_ii,
    "cses_nearest_smaller_values": cses_sorting.nearest_smaller_values,
    "cses_nested_ranges_check": cses_sorting.nested_ranges_check,
    "cses_nested_ranges_count": cses_sorting.nested_ranges_count,
    "cses_playlist": cses_sorting.playlist,
    "cses_reading_books": cses_sorting.reading_books,
    "cses_restaurant_customers": cses_sorting.restaurant_customers,
    "cses_room_allocation": cses_sorting.room_allocation,
    "cses_stick_lengths": cses_sorting.stick_lengths,
    "cses_subarray_divisibility": cses_sorting.subarray_divisibility,
    "cses_subarray_sums_i": cses_sorting.subarray_sums_i,
    "cses_subarray_sums_ii": cses_sorting.subarray_sums_ii,
    "cses_sum_of_four_values": cses_sorting.sum_of_four_values,
    "cses_sum_of_three_values": cses_sorting.sum_of_three_values,
    "cses_sum_of_two_values": cses_sorting.sum_of_two_values,
    "cses_tasks_and_deadlines": cses_sorting.tasks_and_deadlines,
    "cses_towers": cses_sorting.towers,
    "cses_traffic_lights": cses_sorting.traffic_lights,
    "cses_apple_division": cses_intro.apple_division,
    "cses_bit_strings": cses_intro.bit_strings,
    "cses_chessboard_and_queens": cses_intro.chessboard_and_queens,
    "cses_coin_piles": cses_intro.coin_piles,
    "cses_creating_strings": cses_intro.creating_strings,
    "cses_digit_queries": cses_intro.digit_queries,
    "cses_gray_code": cses_intro.gray_code,
    "cses_grid_coloring_i": cses_intro.grid_coloring_i,
    "cses_grid_path_description": cses_intro.grid_path_description,
    "cses_increasing_array": cses_intro.increasing_array,
    "cses_knight_moves_grid": cses_intro.knight_moves_grid,
    "cses_mex_grid_construction": cses_intro.mex_grid_construction,
    "cses_missing_number": cses_intro.missing_number,
    "cses_number_spiral": cses_intro.number_spiral,
    "cses_palindrome_reorder": cses_intro.palindrome_reorder,
    "cses_permutations": cses_intro.permutations,
    "cses_raab_game_i": cses_intro.raab_game_i,
    "cses_repetitions": cses_intro.repetitions,
    "cses_string_reorder": cses_intro.string_reorder,
    "cses_tower_of_hanoi": cses_intro.tower_of_hanoi,
    "cses_trailing_zeros": cses_intro.trailing_zeros,
    "cses_two_knights": cses_intro.two_knights,
    "cses_two_sets": cses_intro.two_sets,
    "cses_weird_algorithm": cses_intro.weird_algorithm,
    "cses_apples_and_bananas": cses_advanced.apples_and_bananas,
    "cses_corner_subgrid_check": cses_advanced.corner_subgrid_check,
    "cses_corner_subgrid_count": cses_advanced.corner_subgrid_count,
    "cses_distinct_routes_ii": cses_advanced.distinct_routes_ii,
    "cses_eulerian_subgraphs": cses_advanced.eulerian_subgraphs,
    "cses_hamming_distance": cses_advanced.hamming_distance,
    "cses_houses_and_schools": cses_advanced.houses_and_schools,
    "cses_meet_in_the_middle": cses_advanced.meet_in_the_middle,
    "cses_monster_game_i": cses_advanced.monster_game_i,
    "cses_necessary_cities": cses_advanced.necessary_cities,
    "cses_necessary_roads": cses_advanced.necessary_roads,
    "cses_new_roads_queries": cses_advanced.new_roads_queries,
    "cses_one_bit_positions": cses_advanced.one_bit_positions,
    "cses_reachability_queries": cses_advanced.reachability_queries,
    "cses_reachable_nodes": cses_advanced.reachable_nodes,
    "cses_reversals_and_sums": cses_advanced.reversals_and_sums,
    "cses_signal_processing": cses_advanced.signal_processing,
    "cses_substring_reversals": cses_advanced.substring_reversals,
    "cses_task_assignment": cses_advanced.task_assignment,
    "cses_sliding_window_advertisement": cses_windows.sliding_window_advertisement,
    "cses_sliding_window_cost": cses_windows.sliding_window_cost,
    "cses_sliding_window_distinct_values": cses_windows.sliding_window_distinct_values,
    "cses_sliding_window_inversions": cses_windows.sliding_window_inversions,
    "cses_sliding_window_median": cses_windows.sliding_window_median,
    "cses_sliding_window_mex": cses_windows.sliding_window_mex,
    "cses_sliding_window_minimum": cses_windows.sliding_window_minimum,
    "cses_sliding_window_mode": cses_windows.sliding_window_mode,
    "cses_sliding_window_or": cses_windows.sliding_window_or,
    "cses_sliding_window_sum": cses_windows.sliding_window_sum,
    "cses_sliding_window_xor": cses_windows.sliding_window_xor,
    "cses_all_subarray_xors": cses_bitwise.all_subarray_xors,
    "cses_and_subset_count": cses_bitwise.and_subset_count,
    "cses_counting_bits": cses_bitwise.counting_bits,
    "cses_k_subset_xors": cses_bitwise.k_subset_xors,
    "cses_maximum_xor_subarray": cses_bitwise.maximum_xor_subarray,
    "cses_maximum_xor_subset": cses_bitwise.maximum_xor_subset,
    "cses_number_of_subset_xors": cses_bitwise.number_of_subset_xors,
    "cses_sos_bit_problem": cses_bitwise.sos_bit_problem,
    "cses_xor_pyramid_diagonal": cses_bitwise.xor_pyramid_diagonal,
    "cses_xor_pyramid_peak": cses_bitwise.xor_pyramid_peak,
    "cses_xor_pyramid_row": cses_bitwise.xor_pyramid_row,
    "cses_chess_tournament": cses_construction.chess_tournament,
    "cses_distinct_sums_grid": cses_construction.distinct_sums_grid,
    "cses_filling_trominos": cses_construction.filling_trominos,
    "cses_grid_path_construction": cses_construction.grid_path_construction,
    "cses_inverse_inversions": cses_construction.inverse_inversions,
    "cses_monotone_subsequences": cses_construction.monotone_subsequences,
    "cses_permutation_prime_sums": cses_construction.permutation_prime_sums,
    "cses_third_permutation": cses_construction.third_permutation,
    "cses_acyclic_graph_edges": partial(cses_advanced_graph.oracle, "acyclic_graph_edges"),
    "cses_bus_companies": partial(cses_advanced_graph.oracle, "bus_companies"),
    "cses_course_schedule_ii": partial(cses_advanced_graph.oracle, "course_schedule_ii"),
    "cses_creating_offices": partial(cses_advanced_graph.oracle, "creating_offices"),
    "cses_critical_cities": partial(cses_advanced_graph.oracle, "critical_cities"),
    "cses_even_outdegree_edges": partial(cses_advanced_graph.oracle, "even_outdegree_edges"),
    "cses_fixed_length_walk_queries": partial(cses_advanced_graph.oracle, "fixed_length_walk_queries"),
    "cses_flight_route_requests": partial(cses_advanced_graph.oracle, "flight_route_requests"),
    "cses_forbidden_cities": partial(cses_advanced_graph.oracle, "forbidden_cities"),
    "cses_graph_coloring": partial(cses_advanced_graph.oracle, "graph_coloring"),
    "cses_graph_girth": partial(cses_advanced_graph.oracle, "graph_girth"),
    "cses_mst_edge_check": partial(cses_advanced_graph.oracle, "mst_edge_check"),
    "cses_mst_edge_cost": partial(cses_advanced_graph.oracle, "mst_edge_cost"),
    "cses_mst_edge_set_check": partial(cses_advanced_graph.oracle, "mst_edge_set_check"),
    "cses_nearest_shops": partial(cses_advanced_graph.oracle, "nearest_shops"),
    "cses_network_breakdown": partial(cses_advanced_graph.oracle, "network_breakdown"),
    "cses_network_renovation": partial(cses_advanced_graph.oracle, "network_renovation"),
    "cses_new_flight_routes": partial(cses_advanced_graph.oracle, "new_flight_routes"),
    "cses_prufer_code": partial(cses_advanced_graph.oracle, "prufer_code"),
    "cses_split_into_two_paths": partial(cses_advanced_graph.oracle, "split_into_two_paths"),
    "cses_strongly_connected_edges": partial(cses_advanced_graph.oracle, "strongly_connected_edges"),
    "cses_transfer_speeds_sum": partial(cses_advanced_graph.oracle, "transfer_speeds_sum"),
    "cses_tree_coin_collecting_i": partial(cses_advanced_graph.oracle, "tree_coin_collecting_i"),
    "cses_tree_coin_collecting_ii": partial(cses_advanced_graph.oracle, "tree_coin_collecting_ii"),
    "cses_tree_isomorphism_i": partial(cses_advanced_graph.oracle, "tree_isomorphism_i"),
    "cses_tree_isomorphism_ii": partial(cses_advanced_graph.oracle, "tree_isomorphism_ii"),
    "cses_tree_traversals": partial(cses_advanced_graph.oracle, "tree_traversals"),
    "cses_visiting_cities": partial(cses_advanced_graph.oracle, "visiting_cities"),
    "cses_all_letter_subgrid_count_i": partial(cses_counting.oracle, "all_letter_subgrid_count_i"),
    "cses_all_letter_subgrid_count_ii": partial(cses_counting.oracle, "all_letter_subgrid_count_ii"),
    "cses_border_subgrid_count_i": partial(cses_counting.oracle, "border_subgrid_count_i"),
    "cses_border_subgrid_count_ii": partial(cses_counting.oracle, "border_subgrid_count_ii"),
    "cses_collecting_numbers_distribution": partial(cses_counting.oracle, "collecting_numbers_distribution"),
    "cses_counting_bishops": partial(cses_counting.oracle, "counting_bishops"),
    "cses_counting_permutations": partial(cses_counting.oracle, "counting_permutations"),
    "cses_counting_reorders": partial(cses_counting.oracle, "counting_reorders"),
    "cses_counting_sequences": partial(cses_counting.oracle, "counting_sequences"),
    "cses_empty_string": partial(cses_counting.oracle, "empty_string"),
    "cses_filled_subgrid_count_i": partial(cses_counting.oracle, "filled_subgrid_count_i"),
    "cses_filled_subgrid_count_ii": partial(cses_counting.oracle, "filled_subgrid_count_ii"),
    "cses_functional_graph_distribution": partial(cses_counting.oracle, "functional_graph_distribution"),
    "cses_grid_completion": partial(cses_counting.oracle, "grid_completion"),
    "cses_grid_paths_ii": partial(cses_counting.oracle, "grid_paths_ii"),
    "cses_permutation_inversions": partial(cses_counting.oracle, "permutation_inversions"),
    "cses_raab_game_ii": partial(cses_counting.oracle, "raab_game_ii"),
    "cses_tournament_graph_distribution": partial(cses_counting.oracle, "tournament_graph_distribution"),
    "cses_advertisement": partial(cses_additional_i.oracle, "advertisement"),
    "cses_beautiful_permutation_ii": partial(cses_additional_i.oracle, "beautiful_permutation_ii"),
    "cses_bit_inversions": partial(cses_additional_i.oracle, "bit_inversions"),
    "cses_bubble_sort_rounds_i": partial(cses_additional_i.oracle, "bubble_sort_rounds_i"),
    "cses_bubble_sort_rounds_ii": partial(cses_additional_i.oracle, "bubble_sort_rounds_ii"),
    "cses_counting_lcm_arrays": partial(cses_additional_i.oracle, "counting_lcm_arrays"),
    "cses_cyclic_array": partial(cses_additional_i.oracle, "cyclic_array"),
    "cses_distinct_values_splits": partial(cses_additional_i.oracle, "distinct_values_splits"),
    "cses_distinct_values_sum": partial(cses_additional_i.oracle, "distinct_values_sum"),
    "cses_letter_pair_move_game": partial(cses_additional_i.oracle, "letter_pair_move_game"),
    "cses_list_of_sums": partial(cses_additional_i.oracle, "list_of_sums"),
    "cses_maximum_average_subarrays": partial(cses_additional_i.oracle, "maximum_average_subarrays"),
    "cses_maximum_building_i": partial(cses_additional_i.oracle, "maximum_building_i"),
    "cses_multiplication_table": partial(cses_additional_i.oracle, "multiplication_table"),
    "cses_nearest_campsites_i": partial(cses_additional_i.oracle, "nearest_campsites_i"),
    "cses_nearest_campsites_ii": partial(cses_additional_i.oracle, "nearest_campsites_ii"),
    "cses_permutation_subsequence": partial(cses_additional_i.oracle, "permutation_subsequence"),
    "cses_pyramid_array": partial(cses_additional_i.oracle, "pyramid_array"),
    "cses_shortest_subsequence": partial(cses_additional_i.oracle, "shortest_subsequence"),
    "cses_sorting_methods": partial(cses_additional_i.oracle, "sorting_methods"),
    "cses_special_substrings": partial(cses_additional_i.oracle, "special_substrings"),
    "cses_square_subsets": partial(cses_additional_i.oracle, "square_subsets"),
    "cses_stack_weights": partial(cses_additional_i.oracle, "stack_weights"),
    "cses_subarray_sum_constraints": partial(cses_additional_i.oracle, "subarray_sum_constraints"),
    "cses_subsets_with_fixed_average": partial(cses_additional_i.oracle, "subsets_with_fixed_average"),
    "cses_swap_game": partial(cses_additional_i.oracle, "swap_game"),
    "cses_two_array_average": partial(cses_additional_i.oracle, "two_array_average"),
    "cses_water_containers_moves": partial(cses_additional_i.oracle, "water_containers_moves"),
    "cses_water_containers_queries": partial(cses_additional_i.oracle, "water_containers_queries"),
    "cses_writing_numbers": partial(cses_additional_i.oracle, "writing_numbers"),
    "cses_binary_subsequences": partial(cses_additional_ii.oracle, "binary_subsequences"),
    "cses_bit_substrings": partial(cses_additional_ii.oracle, "bit_substrings"),
    "cses_book_shop_ii": partial(cses_additional_ii.oracle, "book_shop_ii"),
    "cses_bouncing_ball_cycle": partial(cses_additional_ii.oracle, "bouncing_ball_cycle"),
    "cses_bouncing_ball_steps": partial(cses_additional_ii.oracle, "bouncing_ball_steps"),
    "cses_coding_company": partial(cses_additional_ii.oracle, "coding_company"),
    "cses_coin_arrangement": partial(cses_additional_ii.oracle, "coin_arrangement"),
    "cses_coin_grid": partial(cses_additional_ii.oracle, "coin_grid"),
    "cses_food_division": partial(cses_additional_ii.oracle, "food_division"),
    "cses_gcd_subsets": partial(cses_additional_ii.oracle, "gcd_subsets"),
    "cses_grid_coloring_ii": partial(cses_additional_ii.oracle, "grid_coloring_ii"),
    "cses_grid_puzzle_i": partial(cses_additional_ii.oracle, "grid_puzzle_i"),
    "cses_grid_puzzle_ii": partial(cses_additional_ii.oracle, "grid_puzzle_ii"),
    "cses_increasing_array_ii": partial(cses_additional_ii.oracle, "increasing_array_ii"),
    "cses_k_subset_sums_i": partial(cses_additional_ii.oracle, "k_subset_sums_i"),
    "cses_k_subset_sums_ii": partial(cses_additional_ii.oracle, "k_subset_sums_ii"),
    "cses_knight_moves_queries": partial(cses_additional_ii.oracle, "knight_moves_queries"),
    "cses_maximum_building_ii": partial(cses_additional_ii.oracle, "maximum_building_ii"),
    "cses_mex_grid_queries": partial(cses_additional_ii.oracle, "mex_grid_queries"),
    "cses_minimum_cost_pairs": partial(cses_additional_ii.oracle, "minimum_cost_pairs"),
    "cses_programmers_and_artists": partial(cses_additional_ii.oracle, "programmers_and_artists"),
    "cses_removing_digits_ii": partial(cses_additional_ii.oracle, "removing_digits_ii"),
    "cses_replace_with_difference": partial(cses_additional_ii.oracle, "replace_with_difference"),
    "cses_reversal_sorting": partial(cses_additional_ii.oracle, "reversal_sorting"),
    "cses_same_sum_subsets": partial(cses_additional_ii.oracle, "same_sum_subsets"),
    "cses_school_excursion": partial(cses_additional_ii.oracle, "school_excursion"),
    "cses_stick_difference": partial(cses_additional_ii.oracle, "stick_difference"),
    "cses_stick_divisions": partial(cses_additional_ii.oracle, "stick_divisions"),
    "cses_swap_round_sorting": partial(cses_additional_ii.oracle, "swap_round_sorting"),
    "cses_two_stacks_sorting": partial(cses_additional_ii.oracle, "two_stacks_sorting"),
    "cses_area_of_rectangles": geometry.cses_area_of_rectangles,
    "cses_book_shop": arrays.cses_book_shop,
    "cses_building_roads": cses_graphs.building_roads,
    "cses_building_teams": graphs.building_teams,
    "cses_coin_collector": cses_graphs.coin_collector,
    "cses_company_queries_i": lambda rng, i: trees.cses_company_queries(rng, i, kth=True),
    "cses_company_queries_ii": lambda rng, i: trees.cses_company_queries(rng, i, kth=False),
    "cses_convex_hull": geometry.cses_convex_hull,
    "cses_counting_divisors": arrays.cses_counting_divisors,
    "cses_counting_paths": lambda rng, i: trees.cses_path_endpoints(rng, i, count_paths=True),
    "cses_counting_patterns": strings.cses_counting_patterns,
    "cses_counting_rooms": cses_graphs.counting_rooms,
    "cses_cycle_finding": cses_graphs.cycle_finding,
    "cses_de_bruijn_sequence": cses_graphs.de_bruijn_sequence,
    "cses_distance_queries": lambda rng, i: trees.cses_path_endpoints(rng, i, count_paths=False),
    "cses_distinct_colors": trees.cses_distinct_colors,
    "cses_distinct_subsequences": strings.distinct_subsequences,
    "cses_distinct_substrings": strings.distinct_substrings,
    "cses_distinct_values_queries": lambda rng, i: cses_ranges.static(rng, i, "distinct"),
    "cses_distinct_values_queries_ii": lambda rng, i: cses_ranges.point_updates(rng, i, "distinct"),
    "cses_dynamic_connectivity": graphs.cses_dynamic_connectivity,
    "cses_dynamic_range_minimum": lambda rng, i: cses_ranges.point_updates(rng, i, "minimum"),
    "cses_dynamic_range_sum": lambda rng, i: cses_ranges.point_updates(rng, i, "sum"),
    "cses_edit_distance": strings.edit_distance,
    "cses_finding_a_centroid": trees.cses_finding_a_centroid,
    "cses_finding_borders": strings.finding_borders,
    "cses_finding_patterns": lambda rng, i: strings.pattern_lookup(rng, i, first=False),
    "cses_finding_periods": strings.finding_periods,
    "cses_fixed_length_paths_ii": trees.cses_fixed_length_paths_ii,
    "cses_flight_discount": cses_graphs.flight_discount,
    "cses_flight_routes": cses_graphs.flight_routes,
    "cses_flight_routes_check": cses_graphs.flight_routes_check,
    "cses_forest_queries": lambda rng, i: cses_ranges.forest(rng, i, dynamic=False),
    "cses_forest_queries_ii": lambda rng, i: cses_ranges.forest(rng, i, dynamic=True),
    "cses_game_routes": cses_graphs.game_routes,
    "cses_giant_pizza": cses_graphs.giant_pizza,
    "cses_graph_paths_i": graphs.cses_graph_paths_i,
    "cses_hamiltonian_flights": graphs.cses_hamiltonian_flights,
    "cses_high_score": cses_graphs.high_score,
    "cses_hotel_queries": cses_ranges.hotels,
    "cses_increasing_array_queries": cses_ranges.increasing,
    "cses_inverse_suffix_array": strings.inverse_suffix_array,
    "cses_knights_tour": cses_graphs.knights_tour,
    "cses_labyrinth": cses_graphs.labyrinth,
    "cses_line_segments_trace_i": lambda rng, i: geometry.cses_line_segments_trace(rng, i, full=True),
    "cses_line_segments_trace_ii": lambda rng, i: geometry.cses_line_segments_trace(rng, i, full=False),
    "cses_lines_and_queries_i": lambda rng, i: geometry.cses_lines_and_queries(rng, i, full=True),
    "cses_lines_and_queries_ii": lambda rng, i: geometry.cses_lines_and_queries(rng, i, full=False),
    "cses_list_removals": arrays.cses_list_removals,
    "cses_longest_flight_route": graphs.longest_flight_route,
    "cses_longest_palindrome": strings.longest_palindrome,
    "cses_mail_delivery": graphs.mail_delivery,
    "cses_maximum_manhattan_distances": lambda rng, i: geometry.cses_manhattan_distances(rng, i, maximum=True),
    "cses_minimal_rotation": strings.cses_minimal_rotation,
    "cses_minimizing_coins": arrays.cses_minimizing_coins,
    "cses_minimum_euclidean_distance": geometry.cses_minimum_euclidean_distance,
    "cses_missing_coin_sum_queries": cses_ranges.missing_coin,
    "cses_monsters": graphs.monsters,
    "cses_movie_festival_queries": cses_ranges.movies,
    "cses_palindrome_queries": strings.palindrome_queries,
    "cses_parcel_delivery": graphs.parcel_delivery,
    "cses_path_queries": lambda rng, i: trees.cses_dynamic_tree_queries(rng, i, query="root_sum"),
    "cses_path_queries_ii": lambda rng, i: trees.cses_dynamic_tree_queries(rng, i, query="path_max"),
    "cses_pattern_positions": lambda rng, i: strings.pattern_lookup(rng, i, first=True),
    "cses_pizzeria_queries": lambda rng, i: cses_ranges.point_updates(rng, i, "pizzeria"),
    "cses_planets_and_kingdoms": cses_graphs.planets_and_kingdoms,
    "cses_planets_queries_i": lambda rng, _: graphs.planets_case(rng, "jump"),
    "cses_planets_queries_ii": lambda rng, _: graphs.planets_case(rng, "distance"),
    "cses_planets_cycles": lambda rng, _: graphs.planets_case(rng, "cycles"),
    "cses_monster_game_ii": arrays.cses_monster_game_ii,
    "cses_orthogonal_intersections": geometry.cses_orthogonal_intersections,
    "cses_point_in_polygon": geometry.cses_point_in_polygon,
    "cses_point_location_test": geometry.cses_point_location_test,
    "cses_polygon_area": geometry.cses_polygon_area,
    "cses_polygon_lattice_points": geometry.cses_polygon_lattice_points,
    "cses_prefix_sum_queries": lambda rng, i: cses_ranges.point_updates(rng, i, "prefix"),
    "cses_range_interval_queries": cses_ranges.range_intervals,
    "cses_range_queries_and_copies": cses_ranges.copies,
    "cses_range_update_queries": lambda rng, i: cses_ranges.range_updates(rng, i, point_only=True),
    "cses_range_updates_and_sums": lambda rng, i: cses_ranges.range_updates(rng, i, point_only=False),
    "cses_range_xor": lambda rng, i: cses_ranges.static(rng, i, "xor"),
    "cses_repeating_substring": strings.repeating_substring,
    "cses_required_substring": strings.required_substring,
    "cses_road_construction": cses_graphs.road_construction,
    "cses_robot_path": geometry.cses_robot_path,
    "cses_round_trip": lambda rng, index: cses_graphs.round_trip(rng, index, False),
    "cses_round_trip_ii": lambda rng, index: cses_graphs.round_trip(rng, index, True),
    "cses_salary_queries": cses_ranges.salaries,
    "cses_school_dance": graphs.school_dance,
    "cses_shortest_routes_i": cses_graphs.shortest_routes_i,
    "cses_shortest_routes_ii": graphs.shortest_routes_ii,
    "cses_segment_intersection": geometry.cses_segment_intersection,
    "cses_static_range_minimum": arrays.cses_static_range_minimum,
    "cses_static_range_sum": lambda rng, i: cses_ranges.static(rng, i, "sum"),
    "cses_string_functions": strings.string_functions,
    "cses_string_transform": strings.string_transform,
    "cses_subarray_sum_queries": lambda rng, i: cses_ranges.point_updates(rng, i, "subarray"),
    "cses_subarray_sum_queries_ii": lambda rng, i: cses_ranges.static(rng, i, "subarray"),
    "cses_subordinates": trees.cses_subordinates,
    "cses_substring_distribution": strings.substring_distribution,
    "cses_substring_order_i": lambda rng, i: strings.substring_order(rng, i, repeats=False),
    "cses_substring_order_ii": lambda rng, i: strings.substring_order(rng, i, repeats=True),
    "cses_subtree_queries": lambda rng, i: trees.cses_dynamic_tree_queries(rng, i, query="subtree_sum"),
    "cses_teleporters_path": cses_graphs.teleporters_path,
    "cses_tree_diameter": lambda rng, i: trees.cses_tree_eccentricities(rng, i, diameter=True),
    "cses_tree_distances_i": lambda rng, i: trees.cses_tree_eccentricities(rng, i, diameter=False),
    "cses_tree_distances_ii": trees.cses_tree_distances_ii,
    "cses_tree_matching": trees.cses_tree_matching,
    "cses_visible_buildings_queries": lambda rng, i: cses_ranges.static(rng, i, "visible"),
    "cses_word_combinations": strings.word_combinations,
    "cut_and_paste": arrays.cut_and_paste,
    "download_speed": graphs.download_speed,
    "dynamic_lca": trees.dynamic_lca,
    "fft_polynomial_product": arrays.fft_polynomial_product,
    "fixed_length_paths": trees.fixed_length_paths,
    "gomory_hu_min_cut": graphs.gomory_hu_min_cut,
    "heavy_snowfall": trees.heavy_snowfall,
    "investigation": graphs.investigation,
    "polynomial_queries": arrays.polynomial_queries,
    "range_add_range_sum": arrays.range_add_range_sum,
    "luogu_difference_constraints": graphs.difference_constraints,
    "road_reparation": graphs.road_reparation,
    "robotic_sort": arrays.robotic_sort,
    "string_matching": strings.string_matching,
    "timus_palindromes": strings.timus_palindromes,
    "tree_path_affine_sum": trees.tree_path_affine_sum,
}

GRAPH_CHECKS = {"distinct_routes": routes, "police_chase": chase, "message_route": message}
PARTITION_CHECKS = {"cses_knuth_division", "cses_subarray_squares"}
NAMES = sorted(GENERATORS.keys() | GRAPH_CHECKS.keys() | PARTITION_CHECKS | cses_interactive.JUDGES.keys())


def preview(text, limit=8000):
    if len(text) <= limit:
        return text
    return text[:limit] + f"\n… ({len(text) - limit} more characters)\n"


def run(name, binary, repeats, seed, timeout=5, case_index=None, failure_dir=None):
    rng = random.Random(seed)
    if case_index is not None:
        repeats = case_index + 1
    if name in cses_interactive.JUDGES:
        cses_interactive.run_generated(name, binary, rng, repeats, seed, timeout, case_index, failure_dir)
        return
    graph_check = GRAPH_CHECKS.get(name)
    for case in range(repeats):
        if graph_check:
            count, edges = make_graph(rng, name == "distinct_routes")
            if case == 0:
                count, edges = 4, [(1, 2), (1, 3), (2, 4), (3, 4)]
            elif case == 1:
                count, edges = 2, []
            data = f"{count} {len(edges)}\n" + "".join(f"{a} {b}\n" for a, b in edges)
        elif name in GENERATORS:
            data, expected = GENERATORS[name](rng, case)
        else:
            count = rng.randrange(1, 10)
            values = [rng.randrange(1, 16) for _ in range(count)]
            if name == "cses_knuth_division":
                expected = [interval_merge(values)]
                data = f"{count}\n"
            else:
                groups = rng.randrange(1, count + 1)
                expected = [partition(values, groups)]
                data = f"{count} {groups}\n"
            data += " ".join(map(str, values)) + "\n"
        if case_index is not None and case != case_index:
            continue
        expected_text = None if graph_check or callable(expected) else " ".join(map(str, expected))
        actual = stderr = b""
        output = ""
        try:
            result = subprocess.run([binary], input=data.encode("utf-8"), capture_output=True, timeout=timeout)
            actual, stderr = result.stdout, result.stderr
            output = actual.decode("utf-8")
            result.check_returncode()
            if graph_check:
                graph_check(count, edges, output)
            elif expected_text is None:
                expected(output)
            elif output.split() != expected_text.split():
                raise ValueError(f"expected {preview(expected_text)}")
        except (AssertionError, ValueError, subprocess.SubprocessError) as error:
            if isinstance(error, subprocess.TimeoutExpired):
                actual, stderr = error.stdout or b"", error.stderr or b""
                output = actual.decode("utf-8", errors="replace")
            suffix = ""
            if failure_dir is not None:
                files = {"input.in": data.encode("utf-8"), "actual.out": actual, "stderr.txt": stderr}
                if expected_text is not None:
                    files["expected.out"] = (expected_text + "\n").encode("utf-8")
                suffix = save_failure(failure_dir, name, seed, case, error, files)
            diagnostics = preview(stderr.decode("utf-8", errors="replace"))
            if diagnostics:
                suffix = "\nStderr:\n" + diagnostics + suffix
            raise ValueError(
                f"{name} oracle seed {seed}, case {case}: {error}\n"
                f"Input:\n{preview(data)}Output:\n{preview(output)}{suffix}"
            ) from error
    if case_index is None:
        print(f"{name}: {repeats} semantic oracle cases passed.")
    else:
        print(f"{name}: semantic oracle seed {seed}, case {case_index} passed.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("name", nargs="?", choices=NAMES)
    parser.add_argument("binary", nargs="?")
    parser.add_argument("--list", action="store_true", help="print IDs implemented by the oracle runner")
    parser.add_argument("--list-interactive", action="store_true", help="print IDs with a live judge")
    parser.add_argument("--fixture", action="append", nargs=2, type=Path, default=[],
                        metavar=("HIDDEN_INPUT", "EXPECTED"), help="run an interactive fixture")
    parser.add_argument("--cases", type=int, default=48)
    parser.add_argument("--seed", type=int, default=80881)
    parser.add_argument("--case-index", type=int, help="replay only this zero-based generated case")
    parser.add_argument("--failure-dir", type=Path, help="save the generated counterexample on rejection")
    parser.add_argument("--timeout", type=float, default=5)
    args = parser.parse_args()
    if args.list:
        print("\n".join(NAMES))
    elif args.list_interactive:
        print("\n".join(sorted(cses_interactive.JUDGES)))
    else:
        if args.name is None or args.binary is None or args.cases < 1:
            parser.error("a submission ID, binary, and positive case count are required")
        if args.case_index is not None and (args.case_index < 0 or args.fixture):
            parser.error("--case-index requires a nonnegative generated case index")
        if args.failure_dir is not None and args.fixture:
            parser.error("--failure-dir requires a generated case")
        if not 0 < args.timeout < float("inf"):
            parser.error("--timeout must be positive and finite")
        try:
            if args.fixture:
                if args.name not in cses_interactive.JUDGES:
                    raise ValueError("--fixture requires an interactive submission ID")
                for input_file, expected_file in args.fixture:
                    cses_interactive.run_fixture(args.name, args.binary, input_file, expected_file, args.timeout)
            else:
                run(args.name, args.binary, args.cases, args.seed, args.timeout, args.case_index, args.failure_dir)
        except (OSError, ValueError) as error:
            parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
