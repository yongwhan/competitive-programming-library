# Verification and submission catalog

Every row links a public header to named regression tests and a complete judge solution. CI compiles headers independently and exercises those tests with GCC, Clang, and sanitizers.

All submissions are bundled, compiled without the library include path, and run against local fixtures. **Upstream** means CI also runs the pinned Library Checker generators and checkers. **Semantic oracle** marks adapters tested on seeded inputs against an independent answer or witness validator. **Contest data** means CI checks the standalone adapter or exact booklet code against published judge data. **Fixtures** means CI checks the input/output fixtures locally. **Interactive judge** means fixtures and seeded tests use a live local protocol judge to check messages, query limits, and the final result.

Coverage across 606 submissions includes 160 pinned Library Checker adapters, 426 adapters with an independent oracle, and 24 adapters with published judge data. 0 submissions have local fixtures as their only evidence. An adapter can have more than one type of evidence. See [replay instructions](practice.md#replay-independent-adapters-and-published-aoj-cases).

The ZIP includes ready-to-submit C++17 files under `submissions/`. To export them from a checkout, run `python3 tools/catalog.py export /tmp/submissions`. Pass an ID after the directory to export one file.

| Public header | Regression tests | Judge submissions |
| --- | --- | --- |
| [`data-structures/aggregate_deque.hpp`](../include/data-structures/aggregate_deque.hpp) · [Guide](reference/data-structures/aggregate_deque.md) | [compact_sequence_algorithms.cpp](../tests/compact_sequence_algorithms.cpp) (`test_aggregate_deque`) | [`deque_operate_all_composite`](#deque-operate-all-composite) |
| [`data-structures/aggregate_queue.hpp`](../include/data-structures/aggregate_queue.hpp) · [Guide](reference/data-structures/aggregate_queue.md) | [data_structures.cpp](../tests/data_structures.cpp) (`test_aggregate_queue`) | [`queue_operate_all_composite`](#queue-operate-all-composite) |
| [`data-structures/dense_fenwick_tree_2d.hpp`](../include/data-structures/dense_fenwick_tree_2d.hpp) · [Guide](reference/data-structures/dense_fenwick_tree_2d.md) | [fenwick_treap_dominators.cpp](../tests/fenwick_treap_dominators.cpp) (`test_fenwick_tree_2d`, `test_fenwick_tree_2d_at_scale`) | [`point_add_rectangle_sum`](#point-add-rectangle-sum) |
| [`data-structures/disjoint_set.hpp`](../include/data-structures/disjoint_set.hpp) · [Guide](reference/data-structures/disjoint_set.md) | [data_structures.cpp](../tests/data_structures.cpp) (`test_known_cases`, `test_against_reference_models`) | [`unionfind`](#unionfind), [`cses_counting_rooms`](#cses-counting-rooms), [`cses_building_roads`](#cses-building-roads), [`cses_road_construction`](#cses-road-construction), [`cses_eulerian_subgraphs`](#cses-eulerian-subgraphs), [`cses_network_breakdown`](#cses-network-breakdown), [`atcoder_decayed_bridges`](#atcoder-decayed-bridges), [`connected_components_of_complement_graph`](#connected-components-of-complement-graph), [`range_parallel_unionfind`](#range-parallel-unionfind), [`incremental_minimum_spanning_forest`](#incremental-minimum-spanning-forest) |
| [`data-structures/disjoint_sparse_table.hpp`](../include/data-structures/disjoint_sparse_table.hpp) · [Guide](reference/data-structures/disjoint_sparse_table.md) | [dynamic_trees_and_static_ranges.cpp](../tests/dynamic_trees_and_static_ranges.cpp) (`test_disjoint_sparse_table`, `test_disjoint_sparse_table_at_scale`) | [`static_range_sum`](#static-range-sum), [`cses_subarray_sum_queries_ii`](#cses-subarray-sum-queries-ii) |
| [`data-structures/fenwick_tree.hpp`](../include/data-structures/fenwick_tree.hpp) · [Guide](reference/data-structures/fenwick_tree.md) | [data_structures.cpp](../tests/data_structures.cpp) (`test_known_cases`, `test_against_reference_models`, `test_fenwick_build_and_order`) | [`point_add_range_sum`](#point-add-range-sum), [`cses_list_removals`](#cses-list-removals), [`cses_subtree_queries`](#cses-subtree-queries), [`cses_path_queries`](#cses-path-queries), [`cses_distinct_colors`](#cses-distinct-colors), [`cses_dynamic_range_sum`](#cses-dynamic-range-sum), [`cses_range_update_queries`](#cses-range-update-queries), [`cses_salary_queries`](#cses-salary-queries), [`cses_visible_buildings_queries`](#cses-visible-buildings-queries), [`cses_distinct_values_queries`](#cses-distinct-values-queries), [`cses_increasing_subsequence_ii`](#cses-increasing-subsequence-ii), [`predecessor_problem`](#predecessor-problem), [`static_range_sum_with_upper_bound`](#static-range-sum-with-upper-bound), [`static_rectangle_add_rectangle_sum`](#static-rectangle-add-rectangle-sum), [`set_xor_min`](#set-xor-min), [`kattis_turbo`](#kattis-turbo) |
| [`data-structures/fenwick_tree_2d.hpp`](../include/data-structures/fenwick_tree_2d.hpp) · [Guide](reference/data-structures/fenwick_tree_2d.md) | [fenwick_treap_dominators.cpp](../tests/fenwick_treap_dominators.cpp) (`test_fenwick_tree_2d`, `test_fenwick_tree_2d_at_scale`) | [`point_add_rectangle_sum`](#point-add-rectangle-sum), [`rectangle_add_point_get`](#rectangle-add-point-get) |
| [`data-structures/grid_range_sum.hpp`](../include/data-structures/grid_range_sum.hpp) · [Guide](reference/data-structures/grid_range_sum.md) | [range_query_structures.cpp](../tests/range_query_structures.cpp) (`test_grid_range_sum`) | [`cses_forest_queries`](#cses-forest-queries), [`cses_forest_queries_ii`](#cses-forest-queries-ii) |
| [`data-structures/implicit_treap.hpp`](../include/data-structures/implicit_treap.hpp) · [Guide](reference/data-structures/implicit_treap.md) | [fenwick_treap_dominators.cpp](../tests/fenwick_treap_dominators.cpp) (`test_implicit_treap`, `test_implicit_treap_at_scale`)<br>[treap_and_incremental_assignment.cpp](../tests/treap_and_incremental_assignment.cpp) (`test_treap_split_merge`, `test_treap_split_merge_at_scale`)<br>[treap_navigation_and_assignment_duals.cpp](../tests/treap_navigation_and_assignment_duals.cpp) (`test_treap_navigation`, `test_treap_navigation_at_scale`)<br>[lazy_treap_and_link_cut.cpp](../tests/lazy_treap_and_link_cut.cpp) (`test_lazy_treap`, `test_lazy_treap_at_scale`)<br>[position_dependent_lazy.cpp](../tests/position_dependent_lazy.cpp) (`test_position_dependent_treap`, `test_position_dependent_treap_at_scale`) | [`cut_and_paste`](#cut-and-paste), [`dynamic_sequence_range_affine_range_sum`](#dynamic-sequence-range-affine-range-sum), [`polynomial_queries`](#polynomial-queries), [`range_reverse_range_sum`](#range-reverse-range-sum), [`robotic_sort`](#robotic-sort), [`cses_reversals_and_sums`](#cses-reversals-and-sums), [`cses_substring_reversals`](#cses-substring-reversals) |
| [`data-structures/lazy_action.hpp`](../include/data-structures/lazy_action.hpp) · [Guide](reference/data-structures/lazy_action.md) | [lazy_treap_and_link_cut.cpp](../tests/lazy_treap_and_link_cut.cpp) (`test_lazy_treap`, `test_lazy_link_cut`)<br>[position_dependent_lazy.cpp](../tests/position_dependent_lazy.cpp) (`test_position_dependent_treap`, `test_position_dependent_link_cut`) | [`dynamic_sequence_range_affine_range_sum`](#dynamic-sequence-range-affine-range-sum), [`heavy_snowfall`](#heavy-snowfall), [`polynomial_queries`](#polynomial-queries), [`tree_path_affine_sum`](#tree-path-affine-sum) |
| [`data-structures/lazy_segment_tree.hpp`](../include/data-structures/lazy_segment_tree.hpp) · [Guide](reference/data-structures/lazy_segment_tree.md) | [lazy_and_convolution.cpp](../tests/lazy_and_convolution.cpp) (`test_lazy_small`, `test_lazy_constraint_scale`)<br>[search_and_transforms.cpp](../tests/search_and_transforms.cpp) (`test_segment_boundaries`) | [`range_affine_range_sum`](#range-affine-range-sum), [`range_add_range_min`](#range-add-range-min), [`range_affine_point_get`](#range-affine-point-get), [`cses_increasing_array_queries`](#cses-increasing-array-queries), [`cses_range_updates_and_sums`](#cses-range-updates-and-sums), [`range_set_range_composite`](#range-set-range-composite), [`range_affine_range_sum_large_array`](#range-affine-range-sum-large-array), [`point_set_tree_path_composite_sum_fixed_root`](#point-set-tree-path-composite-sum-fixed-root) |
| [`data-structures/li_chao_tree.hpp`](../include/data-structures/li_chao_tree.hpp) · [Guide](reference/data-structures/li_chao_tree.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_li_chao_tree`) | [`line_add_get_min`](#line-add-get-min), [`segment_add_get_min`](#segment-add-get-min), [`cses_monster_game_ii`](#cses-monster-game-ii), [`cses_line_segments_trace_i`](#cses-line-segments-trace-i), [`cses_line_segments_trace_ii`](#cses-line-segments-trace-ii), [`cses_lines_and_queries_i`](#cses-lines-and-queries-i), [`cses_lines_and_queries_ii`](#cses-lines-and-queries-ii), [`cses_monster_game_i`](#cses-monster-game-i) |
| [`data-structures/max_subarray_fold.hpp`](../include/data-structures/max_subarray_fold.hpp) · [Guide](reference/data-structures/max_subarray_fold.md) | [range_query_structures.cpp](../tests/range_query_structures.cpp) (`test_max_subarray_fold`) | [`cses_subarray_sum_queries`](#cses-subarray-sum-queries), [`cses_subarray_sum_queries_ii`](#cses-subarray-sum-queries-ii) |
| [`data-structures/mo_algorithm.hpp`](../include/data-structures/mo_algorithm.hpp) · [Guide](reference/data-structures/mo_algorithm.md) | [mo_algorithm.cpp](../tests/mo_algorithm.cpp) (`test_mo_callbacks`, `test_mo_movement`) | [`static_range_count_distinct`](#static-range-count-distinct), [`static_range_inversions_query`](#static-range-inversions-query), [`static_range_mode_query`](#static-range-mode-query), [`prefix_sum_of_binomial_coefficient`](#prefix-sum-of-binomial-coefficient) |
| [`data-structures/order_update_metrics.hpp`](../include/data-structures/order_update_metrics.hpp) · [Guide](reference/data-structures/order_update_metrics.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_order_update_metrics`) | [`cses_stack_weights`](#cses-stack-weights), [`cses_bit_inversions`](#cses-bit-inversions) |
| [`data-structures/persistent_lazy_segment_tree.hpp`](../include/data-structures/persistent_lazy_segment_tree.hpp) · [Guide](reference/data-structures/persistent_lazy_segment_tree.md) | [versions_contours_arborescences.cpp](../tests/versions_contours_arborescences.cpp) (`test_persistent_versions`) | [`persistent_range_affine_range_sum`](#persistent-range-affine-range-sum), [`cses_range_queries_and_copies`](#cses-range-queries-and-copies) |
| [`data-structures/point_range_fold.hpp`](../include/data-structures/point_range_fold.hpp) · [Guide](reference/data-structures/point_range_fold.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_point_range_fold`) | [`point_set_range_composite`](#point-set-range-composite) |
| [`data-structures/potential_constraints.hpp`](../include/data-structures/potential_constraints.hpp) · [Guide](reference/data-structures/potential_constraints.md) | [data_structures.cpp](../tests/data_structures.cpp) (`test_potential_constraints`) | [`unionfind_with_potential`](#unionfind-with-potential), [`unionfind_with_potential_non_commutative_group`](#unionfind-with-potential-non-commutative-group) |
| [`data-structures/prefix_fold.hpp`](../include/data-structures/prefix_fold.hpp) · [Guide](reference/data-structures/prefix_fold.md) | [range_query_structures.cpp](../tests/range_query_structures.cpp) (`test_prefix_fold`) | [`cses_static_range_sum`](#cses-static-range-sum), [`cses_range_xor`](#cses-range-xor), [`cses_increasing_array_queries`](#cses-increasing-array-queries) |
| [`data-structures/range_add_sum.hpp`](../include/data-structures/range_add_sum.hpp) · [Guide](reference/data-structures/range_add_sum.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_ranges`) | [`range_add_range_sum`](#range-add-range-sum) |
| [`data-structures/rollback_disjoint_set.hpp`](../include/data-structures/rollback_disjoint_set.hpp) · [Guide](reference/data-structures/rollback_disjoint_set.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_rollback`) | [`persistent_unionfind`](#persistent-unionfind) |
| [`data-structures/rollback_union_find.hpp`](../include/data-structures/rollback_union_find.hpp) · [Guide](reference/data-structures/rollback_union_find.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_rollback_union_find`) | [`persistent_unionfind`](#persistent-unionfind) |
| [`data-structures/segment_tree.hpp`](../include/data-structures/segment_tree.hpp) · [Guide](reference/data-structures/segment_tree.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_segment_tree`)<br>[search_and_transforms.cpp](../tests/search_and_transforms.cpp) (`test_segment_boundaries`) | [`point_set_range_composite`](#point-set-range-composite), [`atcoder_segment_tree`](#atcoder-segment-tree), [`vertex_set_path_composite`](#vertex-set-path-composite), [`cses_path_queries_ii`](#cses-path-queries-ii), [`cses_dynamic_range_minimum`](#cses-dynamic-range-minimum), [`cses_hotel_queries`](#cses-hotel-queries), [`cses_prefix_sum_queries`](#cses-prefix-sum-queries), [`cses_pizzeria_queries`](#cses-pizzeria-queries), [`cses_subarray_sum_queries`](#cses-subarray-sum-queries), [`cses_distinct_values_queries_ii`](#cses-distinct-values-queries-ii), [`cses_palindrome_queries`](#cses-palindrome-queries), [`cses_mountain_range`](#cses-mountain-range), [`point_set_range_composite_large_array`](#point-set-range-composite-large-array), [`atcoder_dp_flowers`](#atcoder-dp-flowers), [`codeforces_sereja_and_brackets`](#codeforces-sereja-and-brackets) |
| [`data-structures/segment_tree_beats.hpp`](../include/data-structures/segment_tree_beats.hpp) · [Guide](reference/data-structures/segment_tree_beats.md) | [range_clamps_and_subset_convolution.cpp](../tests/range_clamps_and_subset_convolution.cpp) (`test_segment_tree_beats`, `test_segment_tree_beats_at_scale`) | [`range_chmin_chmax_add_range_sum`](#range-chmin-chmax-add-range-sum) |
| [`data-structures/sliding_window_folds.hpp`](../include/data-structures/sliding_window_folds.hpp) · [Guide](reference/data-structures/sliding_window_folds.md) | [cses_window_structures.cpp](../tests/cses_window_structures.cpp) (`test_sliding_window_folds`) | [`cses_sliding_window_minimum`](#cses-sliding-window-minimum), [`cses_sliding_window_or`](#cses-sliding-window-or), [`cses_sliding_window_sum`](#cses-sliding-window-sum), [`cses_sliding_window_xor`](#cses-sliding-window-xor) |
| [`data-structures/sliding_window_statistics.hpp`](../include/data-structures/sliding_window_statistics.hpp) · [Guide](reference/data-structures/sliding_window_statistics.md) | [cses_window_structures.cpp](../tests/cses_window_structures.cpp) (`test_sliding_window_statistics`) | [`cses_sliding_window_cost`](#cses-sliding-window-cost), [`cses_sliding_window_distinct_values`](#cses-sliding-window-distinct-values), [`cses_sliding_window_inversions`](#cses-sliding-window-inversions), [`cses_sliding_window_median`](#cses-sliding-window-median), [`cses_sliding_window_mex`](#cses-sliding-window-mex), [`cses_sliding_window_mode`](#cses-sliding-window-mode) |
| [`data-structures/sparse_table.hpp`](../include/data-structures/sparse_table.hpp) · [Guide](reference/data-structures/sparse_table.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_ranges`) | [`cses_static_range_minimum`](#cses-static-range-minimum) |
| [`data-structures/splay_tree.hpp`](../include/data-structures/splay_tree.hpp) · [Guide](reference/data-structures/splay_tree.md) | [dynamic_trees_and_static_ranges.cpp](../tests/dynamic_trees_and_static_ranges.cpp) (`test_splay_tree`, `test_splay_tree_at_scale`) | [`ordered_set`](#ordered-set), [`point_set_range_frequency`](#point-set-range-frequency) |
| [`data-structures/static_range_minimum.hpp`](../include/data-structures/static_range_minimum.hpp) · [Guide](reference/data-structures/static_range_minimum.md) | [compact_sequence_algorithms.cpp](../tests/compact_sequence_algorithms.cpp) (`test_static_range_minimum`) | [`staticrmq`](#staticrmq), [`cses_missing_coin_sum_queries`](#cses-missing-coin-sum-queries) |
| [`data-structures/wavelet_matrix.hpp`](../include/data-structures/wavelet_matrix.hpp) · [Guide](reference/data-structures/wavelet_matrix.md) | [static_order_and_dynamic_connectivity.cpp](../tests/static_order_and_dynamic_connectivity.cpp) (`test_wavelet_matrix`) | [`range_kth_smallest`](#range-kth-smallest), [`static_range_frequency`](#static-range-frequency), [`cses_range_interval_queries`](#cses-range-interval-queries) |
| [`dynamic-programming/bounded_selection.hpp`](../include/dynamic-programming/bounded_selection.hpp) · [Guide](reference/dynamic-programming/bounded_selection.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_bounded_selection`) | [`cses_school_excursion`](#cses-school-excursion), [`cses_replace_with_difference`](#cses-replace-with-difference), [`cses_book_shop_ii`](#cses-book-shop-ii), [`cses_coding_company`](#cses-coding-company) |
| [`dynamic-programming/counting_recurrences.hpp`](../include/dynamic-programming/counting_recurrences.hpp) · [Guide](reference/dynamic-programming/counting_recurrences.md) | [cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_counting_recurrences`) | [`cses_array_description`](#cses-array-description), [`cses_coin_combinations_i`](#cses-coin-combinations-i), [`cses_coin_combinations_ii`](#cses-coin-combinations-ii), [`cses_counting_towers`](#cses-counting-towers), [`cses_dice_combinations`](#cses-dice-combinations) |
| [`dynamic-programming/digit_dp.hpp`](../include/dynamic-programming/digit_dp.hpp) · [Guide](reference/dynamic-programming/digit_dp.md) | [cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_digit_dp`) | [`cses_counting_numbers`](#cses-counting-numbers), [`cses_removing_digits`](#cses-removing-digits) |
| [`dynamic-programming/divide_conquer_dp.hpp`](../include/dynamic-programming/divide_conquer_dp.hpp) · [Guide](reference/dynamic-programming/divide_conquer_dp.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_divide_conquer_dp`) | [`cses_subarray_squares`](#cses-subarray-squares), [`cses_houses_and_schools`](#cses-houses-and-schools) |
| [`dynamic-programming/domino_tilings.hpp`](../include/dynamic-programming/domino_tilings.hpp) · [Guide](reference/dynamic-programming/domino_tilings.md) | [cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_domino_tilings`) | [`cses_counting_tilings`](#cses-counting-tilings) |
| [`dynamic-programming/edit_distance.hpp`](../include/dynamic-programming/edit_distance.hpp) · [Guide](reference/dynamic-programming/edit_distance.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_edit_distance`) | [`cses_edit_distance`](#cses-edit-distance) |
| [`dynamic-programming/equal_pair_removals.hpp`](../include/dynamic-programming/equal_pair_removals.hpp) · [Guide](reference/dynamic-programming/equal_pair_removals.md) | [cses_counting.cpp](../tests/cses_counting.cpp) (`test_pair_removals`) | [`cses_empty_string`](#cses-empty-string) |
| [`dynamic-programming/grid_histogram_distribution.hpp`](../include/dynamic-programming/grid_histogram_distribution.hpp) · [Guide](reference/dynamic-programming/grid_histogram_distribution.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_grid_histogram_distribution`) | [`cses_coin_arrangement`](#cses-coin-arrangement), [`cses_maximum_building_ii`](#cses-maximum-building-ii) |
| [`dynamic-programming/grid_path_dp.hpp`](../include/dynamic-programming/grid_path_dp.hpp) · [Guide](reference/dynamic-programming/grid_path_dp.md) | [cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_grid_path_dp`) | [`cses_grid_paths_i`](#cses-grid-paths-i), [`cses_minimal_grid_path`](#cses-minimal-grid-path) |
| [`dynamic-programming/hamiltonian_paths.hpp`](../include/dynamic-programming/hamiltonian_paths.hpp) · [Guide](reference/dynamic-programming/hamiltonian_paths.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_hamiltonian_paths`) | [`cses_hamiltonian_flights`](#cses-hamiltonian-flights) |
| [`dynamic-programming/interval_dp.hpp`](../include/dynamic-programming/interval_dp.hpp) · [Guide](reference/dynamic-programming/interval_dp.md) | [cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_interval_dp`) | [`cses_projects`](#cses-projects), [`cses_rectangle_cutting`](#cses-rectangle-cutting), [`cses_removal_game`](#cses-removal-game) |
| [`dynamic-programming/knapsack.hpp`](../include/dynamic-programming/knapsack.hpp) · [Guide](reference/dynamic-programming/knapsack.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_knapsack`) | [`cses_book_shop`](#cses-book-shop), [`cses_minimizing_coins`](#cses-minimizing-coins) |
| [`dynamic-programming/knuth_optimization.hpp`](../include/dynamic-programming/knuth_optimization.hpp) · [Guide](reference/dynamic-programming/knuth_optimization.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_knuth_optimization`) | [`cses_knuth_division`](#cses-knuth-division) |
| [`dynamic-programming/letter_subgrid_counts.hpp`](../include/dynamic-programming/letter_subgrid_counts.hpp) · [Guide](reference/dynamic-programming/letter_subgrid_counts.md) | [cses_counting.cpp](../tests/cses_counting.cpp) (`test_letter_subgrid_counts`) | [`cses_filled_subgrid_count_i`](#cses-filled-subgrid-count-i), [`cses_filled_subgrid_count_ii`](#cses-filled-subgrid-count-ii), [`cses_all_letter_subgrid_count_i`](#cses-all-letter-subgrid-count-i), [`cses_all_letter_subgrid_count_ii`](#cses-all-letter-subgrid-count-ii), [`cses_border_subgrid_count_i`](#cses-border-subgrid-count-i), [`cses_border_subgrid_count_ii`](#cses-border-subgrid-count-ii) |
| [`dynamic-programming/longest_common_subsequence.hpp`](../include/dynamic-programming/longest_common_subsequence.hpp) · [Guide](reference/dynamic-programming/longest_common_subsequence.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_lcs`)<br>[catalog_references.cpp](../tests/catalog_references.cpp) (`test_lcs_subsets`)<br>[cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_lcs_reconstruction`) | [`longest_common_subsequence`](#longest-common-subsequence), [`cses_longest_common_subsequence`](#cses-longest-common-subsequence) |
| [`dynamic-programming/longest_increasing_subsequence.hpp`](../include/dynamic-programming/longest_increasing_subsequence.hpp) · [Guide](reference/dynamic-programming/longest_increasing_subsequence.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_strings_and_lis`) | [`longest_increasing_subsequence`](#longest-increasing-subsequence), [`cses_increasing_subsequence`](#cses-increasing-subsequence) |
| [`dynamic-programming/min_plus_convolution.hpp`](../include/dynamic-programming/min_plus_convolution.hpp) · [Guide](reference/dynamic-programming/min_plus_convolution.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_min_plus_convolution`) | [`min_plus_convolution_convex_arbitrary`](#min-plus-convolution-convex-arbitrary), [`min_plus_convolution_convex_convex`](#min-plus-convolution-convex-convex) |
| [`dynamic-programming/subset_dp.hpp`](../include/dynamic-programming/subset_dp.hpp) · [Guide](reference/dynamic-programming/subset_dp.md) | [cses_dp_structures.cpp](../tests/cses_dp_structures.cpp) (`test_subset_dp`) | [`cses_elevator_rides`](#cses-elevator-rides), [`cses_money_sums`](#cses-money-sums), [`cses_two_sets_ii`](#cses-two-sets-ii) |
| [`geometry/circle_intersection.hpp`](../include/geometry/circle_intersection.hpp) · [Guide](reference/geometry/circle_intersection.md) | [geometry_intersections.cpp](../tests/geometry_intersections.cpp) (`test_circle_intersections`) | [`aoj_circle_intersection`](#aoj-circle-intersection) |
| [`geometry/circle_overlap_area.hpp`](../include/geometry/circle_overlap_area.hpp) · [Guide](reference/geometry/circle_overlap_area.md) | [incircle_and_circle_overlap.cpp](../tests/incircle_and_circle_overlap.cpp) (`test_circle_overlap_area`) | [`aoj_circle_overlap_area`](#aoj-circle-overlap-area) |
| [`geometry/circle_polygon_area.hpp`](../include/geometry/circle_polygon_area.hpp) · [Guide](reference/geometry/circle_polygon_area.md) | [circle_tangents_and_polygon_area.cpp](../tests/circle_tangents_and_polygon_area.cpp) (`test_circle_polygon_area`) | [`aoj_circle_polygon_area`](#aoj-circle-polygon-area) |
| [`geometry/circle_tangents.hpp`](../include/geometry/circle_tangents.hpp) · [Guide](reference/geometry/circle_tangents.md) | [circle_tangents_and_polygon_area.cpp](../tests/circle_tangents_and_polygon_area.cpp) (`test_circle_tangents`) | [`aoj_common_circle_tangents`](#aoj-common-circle-tangents), [`aoj_point_circle_tangents`](#aoj-point-circle-tangents) |
| [`geometry/circumcircle.hpp`](../include/geometry/circumcircle.hpp) · [Guide](reference/geometry/circumcircle.md) | [circle_line_and_circumcircle.cpp](../tests/circle_line_and_circumcircle.cpp) (`test_circumcircle`) | [`aoj_circumcircle`](#aoj-circumcircle) |
| [`geometry/closest_pair.hpp`](../include/geometry/closest_pair.hpp) · [Guide](reference/geometry/closest_pair.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_closest_pair`) | [`closest_pair`](#closest-pair), [`cses_minimum_euclidean_distance`](#cses-minimum-euclidean-distance) |
| [`geometry/closest_points.hpp`](../include/geometry/closest_points.hpp) · [Guide](reference/geometry/closest_points.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_closest_points`) | [`aoj_closest_points`](#aoj-closest-points) |
| [`geometry/convex_hull.hpp`](../include/geometry/convex_hull.hpp) · [Guide](reference/geometry/convex_hull.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_convex_hull`) | [`static_convex_hull`](#static-convex-hull), [`cses_convex_hull`](#cses-convex-hull) |
| [`geometry/convex_hull_3d.hpp`](../include/geometry/convex_hull_3d.hpp) · [Guide](reference/geometry/convex_hull_3d.md) · **128-bit integers** | [delaunay_and_3d_hull.cpp](../tests/delaunay_and_3d_hull.cpp) (`test_3d_hull`) | [`omnicircumnavigation`](#omnicircumnavigation) |
| [`geometry/convex_polygon_clipping.hpp`](../include/geometry/convex_polygon_clipping.hpp) · [Guide](reference/geometry/convex_polygon_clipping.md) | [polygon_centroid_and_clipping.cpp](../tests/polygon_centroid_and_clipping.cpp) (`test_convex_polygon_clipping`) | [`aoj_convex_polygon_clipping`](#aoj-convex-polygon-clipping) |
| [`geometry/convex_polygon_distance.hpp`](../include/geometry/convex_polygon_distance.hpp) · [Guide](reference/geometry/convex_polygon_distance.md) · **128-bit integers** | [minkowski_and_polygon_distance.cpp](../tests/minkowski_and_polygon_distance.cpp) (`test_convex_polygon_distance`) | [`aoj_segment_distance`](#aoj-segment-distance) |
| [`geometry/convex_polygon_queries.hpp`](../include/geometry/convex_polygon_queries.hpp) · [Guide](reference/geometry/convex_polygon_queries.md) | [convex_queries_and_circle.cpp](../tests/convex_queries_and_circle.cpp) (`test_convex_queries`) | [`aoj_convex_polygon_queries`](#aoj-convex-polygon-queries) |
| [`geometry/delaunay.hpp`](../include/geometry/delaunay.hpp) · [Guide](reference/geometry/delaunay.md) · **128-bit integers** | [delaunay_and_3d_hull.cpp](../tests/delaunay_and_3d_hull.cpp) (`test_delaunay`) | [`euclidean_mst`](#euclidean-mst) |
| [`geometry/furthest_pair.hpp`](../include/geometry/furthest_pair.hpp) · [Guide](reference/geometry/furthest_pair.md) | [geometry_series_palindromes.cpp](../tests/geometry_series_palindromes.cpp) (`test_furthest_pair`) | [`furthest_pair`](#furthest-pair) |
| [`geometry/half_plane_intersection.hpp`](../include/geometry/half_plane_intersection.hpp) · [Guide](reference/geometry/half_plane_intersection.md) | [polygon_union_and_half_plane.cpp](../tests/polygon_union_and_half_plane.cpp) (`test_half_plane_intersection`) | [`aoj_most_distant_point`](#aoj-most-distant-point) |
| [`geometry/hull_diameter.hpp`](../include/geometry/hull_diameter.hpp) · [Guide](reference/geometry/hull_diameter.md) | [geometry_series_palindromes.cpp](../tests/geometry_series_palindromes.cpp) (`test_furthest_pair`) | [`furthest_pair`](#furthest-pair) |
| [`geometry/integer_point.hpp`](../include/geometry/integer_point.hpp) · [Guide](reference/geometry/integer_point.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_convex_hull`) | [`static_convex_hull`](#static-convex-hull), [`cses_point_location_test`](#cses-point-location-test), [`sort_points_by_argument`](#sort-points-by-argument) |
| [`geometry/line_circle_intersection.hpp`](../include/geometry/line_circle_intersection.hpp) · [Guide](reference/geometry/line_circle_intersection.md) | [circle_line_and_circumcircle.cpp](../tests/circle_line_and_circumcircle.cpp) (`test_line_circle_intersection`) | [`aoj_line_circle_intersection`](#aoj-line-circle-intersection) |
| [`geometry/line_hull_intersection.hpp`](../include/geometry/line_hull_intersection.hpp) · [Guide](reference/geometry/line_hull_intersection.md) | [geometry_intersections.cpp](../tests/geometry_intersections.cpp) (`test_line_hull_intersections`) | [`aoj_line_hull_intersection`](#aoj-line-hull-intersection) |
| [`geometry/manhattan_distance.hpp`](../include/geometry/manhattan_distance.hpp) · [Guide](reference/geometry/manhattan_distance.md) | [cses_geometry_structures.cpp](../tests/cses_geometry_structures.cpp) (`test_manhattan_distance`) | [`cses_maximum_manhattan_distances`](#cses-maximum-manhattan-distances), [`cses_all_manhattan_distances`](#cses-all-manhattan-distances) |
| [`geometry/manhattan_spanning_tree.hpp`](../include/geometry/manhattan_spanning_tree.hpp) · [Guide](reference/geometry/manhattan_spanning_tree.md) | [manhattan_spanning_tree.cpp](../tests/manhattan_spanning_tree.cpp) (`test_manhattan_spanning_tree`) | [`manhattanmst`](#manhattanmst) |
| [`geometry/minimum_enclosing_circle.hpp`](../include/geometry/minimum_enclosing_circle.hpp) · [Guide](reference/geometry/minimum_enclosing_circle.md) · **128-bit integers** | [convex_queries_and_circle.cpp](../tests/convex_queries_and_circle.cpp) (`test_enclosing_circle`, `test_circle_against_oracle`) | [`minimum_enclosing_circle`](#minimum-enclosing-circle) |
| [`geometry/minkowski_sum.hpp`](../include/geometry/minkowski_sum.hpp) · [Guide](reference/geometry/minkowski_sum.md) · **128-bit integers** | [minkowski_and_polygon_distance.cpp](../tests/minkowski_and_polygon_distance.cpp) (`test_minkowski_sum`) | [`codeforces_mogohu_rea`](#codeforces-mogohu-rea) |
| [`geometry/nearest_manhattan.hpp`](../include/geometry/nearest_manhattan.hpp) · [Guide](reference/geometry/nearest_manhattan.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_nearest_manhattan`) | [`cses_nearest_campsites_i`](#cses-nearest-campsites-i), [`cses_nearest_campsites_ii`](#cses-nearest-campsites-ii) |
| [`geometry/orthogonal_intersections.hpp`](../include/geometry/orthogonal_intersections.hpp) · [Guide](reference/geometry/orthogonal_intersections.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_orthogonal_intersections`) | [`cses_orthogonal_intersections`](#cses-orthogonal-intersections) |
| [`geometry/orthogonal_path.hpp`](../include/geometry/orthogonal_path.hpp) · [Guide](reference/geometry/orthogonal_path.md) | [cses_geometry_structures.cpp](../tests/cses_geometry_structures.cpp) (`test_orthogonal_path`) | [`cses_robot_path`](#cses-robot-path) |
| [`geometry/polygon.hpp`](../include/geometry/polygon.hpp) · [Guide](reference/geometry/polygon.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_polygon`) | [`cses_point_in_polygon`](#cses-point-in-polygon), [`cses_polygon_area`](#cses-polygon-area), [`cses_polygon_lattice_points`](#cses-polygon-lattice-points) |
| [`geometry/polygon_centroid.hpp`](../include/geometry/polygon_centroid.hpp) · [Guide](reference/geometry/polygon_centroid.md) | [polygon_centroid_and_clipping.cpp](../tests/polygon_centroid_and_clipping.cpp) (`test_polygon_centroid`) | [`codeforces_polygon_balance`](#codeforces-polygon-balance) |
| [`geometry/polygon_union_area.hpp`](../include/geometry/polygon_union_area.hpp) · [Guide](reference/geometry/polygon_union_area.md) | [polygon_union_and_half_plane.cpp](../tests/polygon_union_and_half_plane.cpp) (`test_polygon_union_area`) | [`abstract_art`](#abstract-art) |
| [`geometry/polyhedron_volume.hpp`](../include/geometry/polyhedron_volume.hpp) · [Guide](reference/geometry/polyhedron_volume.md) · **128-bit integers** | [geometry_3d_measurements.cpp](../tests/geometry_3d_measurements.cpp) (`test_polyhedron_volume`) | [`polycut_total_volume`](#polycut-total-volume) |
| [`geometry/rectangle_union.hpp`](../include/geometry/rectangle_union.hpp) · [Guide](reference/geometry/rectangle_union.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_rectangle_union`) | [`area_of_union_of_rectangles`](#area-of-union-of-rectangles), [`cses_area_of_rectangles`](#cses-area-of-rectangles) |
| [`geometry/segment_intersection.hpp`](../include/geometry/segment_intersection.hpp) · [Guide](reference/geometry/segment_intersection.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_segment_intersection`) | [`cses_segment_intersection`](#cses-segment-intersection) |
| [`geometry/spherical_distance.hpp`](../include/geometry/spherical_distance.hpp) · [Guide](reference/geometry/spherical_distance.md) | [geometry_3d_measurements.cpp](../tests/geometry_3d_measurements.cpp) (`test_spherical_distance`) | [`aoj_spherical_distance`](#aoj-spherical-distance) |
| [`geometry/static_rectangle_sum.hpp`](../include/geometry/static_rectangle_sum.hpp) · [Guide](reference/geometry/static_rectangle_sum.md) | [sweep_line_and_optimized_dp.cpp](../tests/sweep_line_and_optimized_dp.cpp) (`test_static_rectangle_sum`) | [`rectangle_sum`](#rectangle-sum) |
| [`geometry/triangle_incircle.hpp`](../include/geometry/triangle_incircle.hpp) · [Guide](reference/geometry/triangle_incircle.md) | [incircle_and_circle_overlap.cpp](../tests/incircle_and_circle_overlap.cpp) (`test_triangle_incircle`) | [`aoj_triangle_incircle`](#aoj-triangle-incircle) |
| [`graphs/advanced_unweighted.hpp`](../include/graphs/advanced_unweighted.hpp) · [Guide](reference/graphs/advanced_unweighted.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_advanced_unweighted`) | [`cses_nearest_shops`](#cses-nearest-shops), [`cses_course_schedule_ii`](#cses-course-schedule-ii), [`cses_graph_girth`](#cses-graph-girth), [`cses_fixed_length_walk_queries`](#cses-fixed-length-walk-queries), [`cses_split_into_two_paths`](#cses-split-into-two-paths), [`enumerate_triangles`](#enumerate-triangles) |
| [`graphs/assignment_matching.hpp`](../include/graphs/assignment_matching.hpp) · [Guide](reference/graphs/assignment_matching.md) | [assignment_and_decomposition.cpp](../tests/assignment_and_decomposition.cpp) (`test_hungarian_assignment`) | [`assignment`](#assignment) |
| [`graphs/bellman_ford.hpp`](../include/graphs/bellman_ford.hpp) · [Guide](reference/graphs/bellman_ford.md) | [advanced_algorithms.cpp](../tests/advanced_algorithms.cpp) (`test_bellman_ford`, `test_bellman_ford_at_scale`)<br>[routing_recipes.cpp](../tests/routing_recipes.cpp) (`test_difference_constraints`) | [`shortest_path_negative_edges`](#shortest-path-negative-edges), [`luogu_difference_constraints`](#luogu-difference-constraints), [`cses_high_score`](#cses-high-score), [`cses_cycle_finding`](#cses-cycle-finding), [`kattis_shortestpath3`](#kattis-shortestpath3) |
| [`graphs/biconnectivity.hpp`](../include/graphs/biconnectivity.hpp) · [Guide](reference/graphs/biconnectivity.md) | [tree_connectivity.cpp](../tests/tree_connectivity.cpp) (`test_biconnectivity`, `test_long_chain`) | [`biconnected_components`](#biconnected-components), [`two_edge_connected_components`](#two-edge-connected-components), [`cses_necessary_cities`](#cses-necessary-cities), [`cses_necessary_roads`](#cses-necessary-roads) |
| [`graphs/bipartite_coloring.hpp`](../include/graphs/bipartite_coloring.hpp) · [Guide](reference/graphs/bipartite_coloring.md) | [routing_recipes.cpp](../tests/routing_recipes.cpp) (`test_bipartite_coloring`) | [`cses_building_teams`](#cses-building-teams) |
| [`graphs/bipartite_right_matching.hpp`](../include/graphs/bipartite_right_matching.hpp) · [Guide](reference/graphs/bipartite_right_matching.md) | [advanced_algorithms.cpp](../tests/advanced_algorithms.cpp) (`test_bipartite_right_matching`) | [`cses_school_dance`](#cses-school-dance) |
| [`graphs/blocked_reachability.hpp`](../include/graphs/blocked_reachability.hpp) · [Guide](reference/graphs/blocked_reachability.md) | [cses_advanced_structures.cpp](../tests/cses_advanced_structures.cpp) (`test_blocked_reachability`) | [`cses_reachability_queries`](#cses-reachability-queries), [`cses_reachable_nodes`](#cses-reachable-nodes) |
| [`graphs/blossom_matching.hpp`](../include/graphs/blossom_matching.hpp) · [Guide](reference/graphs/blossom_matching.md) | [matching_and_cuts.cpp](../tests/matching_and_cuts.cpp) (`test_blossom_matching`, `test_blossom_matching_at_scale`) | [`general_matching`](#general-matching) |
| [`graphs/connection_history.hpp`](../include/graphs/connection_history.hpp) · [Guide](reference/graphs/connection_history.md) | [cses_advanced_structures.cpp](../tests/cses_advanced_structures.cpp) (`test_connection_history`) | [`cses_new_roads_queries`](#cses-new-roads-queries) |
| [`graphs/connectivity_augmentation.hpp`](../include/graphs/connectivity_augmentation.hpp) · [Guide](reference/graphs/connectivity_augmentation.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_connectivity_augmentation`) | [`cses_network_renovation`](#cses-network-renovation), [`cses_new_flight_routes`](#cses-new-flight-routes) |
| [`graphs/dag_shortest_paths.hpp`](../include/graphs/dag_shortest_paths.hpp) · [Guide](reference/graphs/dag_shortest_paths.md) | [routing_recipes.cpp](../tests/routing_recipes.cpp) (`test_dag_shortest_paths`) | [`atcoder_peddler`](#atcoder-peddler) |
| [`graphs/degree_sequence.hpp`](../include/graphs/degree_sequence.hpp) · [Guide](reference/graphs/degree_sequence.md) | [cses_construction.cpp](../tests/cses_construction.cpp) (`test_degree_sequence`) | [`cses_chess_tournament`](#cses-chess-tournament) |
| [`graphs/dinic_flow.hpp`](../include/graphs/dinic_flow.hpp) · [Guide](reference/graphs/dinic_flow.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_dinic_flow`) | [`download_speed`](#download-speed) |
| [`graphs/directed_arborescence.hpp`](../include/graphs/directed_arborescence.hpp) · [Guide](reference/graphs/directed_arborescence.md) | [versions_contours_arborescences.cpp](../tests/versions_contours_arborescences.cpp) (`test_directed_arborescence`) | [`directedmst`](#directedmst) |
| [`graphs/dominator_tree.hpp`](../include/graphs/dominator_tree.hpp) · [Guide](reference/graphs/dominator_tree.md) | [fenwick_treap_dominators.cpp](../tests/fenwick_treap_dominators.cpp) (`test_dominator_tree`, `test_dominator_tree_at_scale`) | [`dominatortree`](#dominatortree) |
| [`graphs/edge_indexed_cycle.hpp`](../include/graphs/edge_indexed_cycle.hpp) · [Guide](reference/graphs/edge_indexed_cycle.md) | [library_checker_cycle_tree.cpp](../tests/library_checker_cycle_tree.cpp) (`test_edge_indexed_cycle`) | [`cycle_detection`](#cycle-detection), [`cycle_detection_undirected`](#cycle-detection-undirected) |
| [`graphs/edge_orientation.hpp`](../include/graphs/edge_orientation.hpp) · [Guide](reference/graphs/edge_orientation.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_edge_orientation`) | [`cses_acyclic_graph_edges`](#cses-acyclic-graph-edges), [`cses_strongly_connected_edges`](#cses-strongly-connected-edges), [`cses_even_outdegree_edges`](#cses-even-outdegree-edges) |
| [`graphs/eulerian_trail.hpp`](../include/graphs/eulerian_trail.hpp) · [Guide](reference/graphs/eulerian_trail.md) | [eulerian_and_rooted_trees.cpp](../tests/eulerian_and_rooted_trees.cpp) (`test_eulerian_trail`, `test_eulerian_trail_at_scale`) | [`eulerian_trail_directed`](#eulerian-trail-directed), [`eulerian_trail_undirected`](#eulerian-trail-undirected), [`cses_teleporters_path`](#cses-teleporters-path) |
| [`graphs/eulerian_walk.hpp`](../include/graphs/eulerian_walk.hpp) · [Guide](reference/graphs/eulerian_walk.md) | [eulerian_and_rooted_trees.cpp](../tests/eulerian_and_rooted_trees.cpp) (`test_eulerian_trail`, `test_eulerian_trail_at_scale`) | [`eulerian_trail_directed`](#eulerian-trail-directed), [`eulerian_trail_undirected`](#eulerian-trail-undirected), [`cses_de_bruijn_sequence`](#cses-de-bruijn-sequence) |
| [`graphs/exact_coloring.hpp`](../include/graphs/exact_coloring.hpp) · [Guide](reference/graphs/exact_coloring.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_exact_coloring`) | [`cses_graph_coloring`](#cses-graph-coloring) |
| [`graphs/flow_decomposition.hpp`](../include/graphs/flow_decomposition.hpp) · [Guide](reference/graphs/flow_decomposition.md) | [assignment_and_decomposition.cpp](../tests/assignment_and_decomposition.cpp) (`test_flow_decomposition`, `test_flow_decomposition_at_scale`) | [`distinct_routes`](#distinct-routes), [`cses_distinct_routes_ii`](#cses-distinct-routes-ii) |
| [`graphs/flow_network.hpp`](../include/graphs/flow_network.hpp) · [Guide](reference/graphs/flow_network.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_flow`, `test_deep_flow`)<br>[assignment_and_decomposition.cpp](../tests/assignment_and_decomposition.cpp) (`test_flow_decomposition`, `test_flow_decomposition_at_scale`) | [`distinct_routes`](#distinct-routes), [`download_speed`](#download-speed), [`police_chase`](#police-chase), [`bipartite_independent_set`](#bipartite-independent-set) |
| [`graphs/floyd_warshall.hpp`](../include/graphs/floyd_warshall.hpp) · [Guide](reference/graphs/floyd_warshall.md) | [routing_recipes.cpp](../tests/routing_recipes.cpp) (`test_floyd_warshall`) | [`cses_shortest_routes_ii`](#cses-shortest-routes-ii) |
| [`graphs/functional_graph.hpp`](../include/graphs/functional_graph.hpp) · [Guide](reference/graphs/functional_graph.md) | [functional_graph.cpp](../tests/functional_graph.cpp) (`test_functional_graph`, `test_tail_steps_while`) | [`cses_planets_queries_i`](#cses-planets-queries-i), [`cses_planets_queries_ii`](#cses-planets-queries-ii), [`cses_planets_cycles`](#cses-planets-cycles), [`cses_movie_festival_queries`](#cses-movie-festival-queries) |
| [`graphs/general_weighted_matching.hpp`](../include/graphs/general_weighted_matching.hpp) · [Guide](reference/graphs/general_weighted_matching.md) | [general_weighted_matching.cpp](../tests/general_weighted_matching.cpp) (`test_weighted_blossom`, `test_weighted_blossom_against_subsets`) | [`general_weighted_matching`](#general-weighted-matching) |
| [`graphs/gomory_hu_tree.hpp`](../include/graphs/gomory_hu_tree.hpp) · [Guide](reference/graphs/gomory_hu_tree.md) | [matching_and_cuts.cpp](../tests/matching_and_cuts.cpp) (`test_gomory_hu_tree`, `test_gomory_hu_tree_at_scale`) | [`gomory_hu_min_cut`](#gomory-hu-min-cut) |
| [`graphs/grid_assignment.hpp`](../include/graphs/grid_assignment.hpp) · [Guide](reference/graphs/grid_assignment.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_grid_assignment`) | [`cses_coin_grid`](#cses-coin-grid), [`cses_grid_coloring_ii`](#cses-grid-coloring-ii), [`cses_grid_puzzle_i`](#cses-grid-puzzle-i), [`cses_grid_puzzle_ii`](#cses-grid-puzzle-ii) |
| [`graphs/hopcroft_karp.hpp`](../include/graphs/hopcroft_karp.hpp) · [Guide](reference/graphs/hopcroft_karp.md) | [advanced_algorithms.cpp](../tests/advanced_algorithms.cpp) (`test_hopcroft_karp`, `test_hopcroft_karp_at_scale`) | [`bipartitematching`](#bipartitematching) |
| [`graphs/hungarian_assignment.hpp`](../include/graphs/hungarian_assignment.hpp) · [Guide](reference/graphs/hungarian_assignment.md) | [assignment_and_decomposition.cpp](../tests/assignment_and_decomposition.cpp) (`test_hungarian_assignment`, `test_hungarian_assignment_at_scale`)<br>[treap_and_incremental_assignment.cpp](../tests/treap_and_incremental_assignment.cpp) (`test_incremental_hungarian`, `test_incremental_hungarian_at_scale`)<br>[treap_navigation_and_assignment_duals.cpp](../tests/treap_navigation_and_assignment_duals.cpp) (`test_hungarian_duals`, `test_hungarian_duals_at_scale`) | [`assignment`](#assignment), [`cses_task_assignment`](#cses-task-assignment) |
| [`graphs/knight_tour.hpp`](../include/graphs/knight_tour.hpp) · [Guide](reference/graphs/knight_tour.md) | [routing_recipes.cpp](../tests/routing_recipes.cpp) (`test_knight_tour`) | [`cses_knights_tour`](#cses-knights-tour) |
| [`graphs/min_cost_flow.hpp`](../include/graphs/min_cost_flow.hpp) · [Guide](reference/graphs/min_cost_flow.md) | [constraint_algorithms.cpp](../tests/constraint_algorithms.cpp) (`test_min_cost_flow`, `test_large_capacities`) | [`min_cost_b_flow`](#min-cost-b-flow), [`cses_distinct_routes_ii`](#cses-distinct-routes-ii) |
| [`graphs/min_cost_max_flow.hpp`](../include/graphs/min_cost_max_flow.hpp) · [Guide](reference/graphs/min_cost_max_flow.md) | [min_cost_max_flow.cpp](../tests/min_cost_max_flow.cpp) (`test_cost_flow`) | [`cses_parcel_delivery`](#cses-parcel-delivery) |
| [`graphs/minimum_spanning_forest.hpp`](../include/graphs/minimum_spanning_forest.hpp) · [Guide](reference/graphs/minimum_spanning_forest.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_graphs`)<br>[catalog_references.cpp](../tests/catalog_references.cpp) (`test_forest_prim`) | [`road_reparation`](#road-reparation), [`minimum_spanning_tree`](#minimum-spanning-tree), [`cses_transfer_speeds_sum`](#cses-transfer-speeds-sum) |
| [`graphs/mst_edge_queries.hpp`](../include/graphs/mst_edge_queries.hpp) · [Guide](reference/graphs/mst_edge_queries.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_mst_edge_queries`) | [`cses_mst_edge_check`](#cses-mst-edge-check), [`cses_mst_edge_set_check`](#cses-mst-edge-set-check), [`cses_mst_edge_cost`](#cses-mst-edge-cost) |
| [`graphs/offline_dynamic_connectivity.hpp`](../include/graphs/offline_dynamic_connectivity.hpp) · [Guide](reference/graphs/offline_dynamic_connectivity.md) | [static_order_and_dynamic_connectivity.cpp](../tests/static_order_and_dynamic_connectivity.cpp) (`test_offline_dynamic_connectivity`, `test_offline_dynamic_connectivity_at_scale`) | [`cses_dynamic_connectivity`](#cses-dynamic-connectivity) |
| [`graphs/prefix_sum_constraints.hpp`](../include/graphs/prefix_sum_constraints.hpp) · [Guide](reference/graphs/prefix_sum_constraints.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_prefix_sum_constraints`) | [`cses_subarray_sum_constraints`](#cses-subarray-sum-constraints) |
| [`graphs/rectangular_hamilton_path.hpp`](../include/graphs/rectangular_hamilton_path.hpp) · [Guide](reference/graphs/rectangular_hamilton_path.md) | [cses_construction.cpp](../tests/cses_construction.cpp) (`test_rectangular_hamilton_path`) | [`cses_grid_path_construction`](#cses-grid-path-construction) |
| [`graphs/route_connectivity.hpp`](../include/graphs/route_connectivity.hpp) · [Guide](reference/graphs/route_connectivity.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_route_connectivity`) | [`cses_flight_route_requests`](#cses-flight-route-requests), [`cses_critical_cities`](#cses-critical-cities), [`cses_visiting_cities`](#cses-visiting-cities), [`cses_forbidden_cities`](#cses-forbidden-cities) |
| [`graphs/shortest_paths.hpp`](../include/graphs/shortest_paths.hpp) · [Guide](reference/graphs/shortest_paths.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_shortest_paths`)<br>[catalog_references.cpp](../tests/catalog_references.cpp) (`test_dijkstra_floyd_warshall`) | [`investigation`](#investigation), [`shortest_path`](#shortest-path), [`cses_shortest_routes_i`](#cses-shortest-routes-i), [`cses_flight_discount`](#cses-flight-discount), [`cses_flight_routes`](#cses-flight-routes), [`cses_bus_companies`](#cses-bus-companies) |
| [`graphs/solve_two_sat.hpp`](../include/graphs/solve_two_sat.hpp) · [Guide](reference/graphs/solve_two_sat.md) | [constraint_algorithms.cpp](../tests/constraint_algorithms.cpp) (`test_two_sat`) | [`two_sat`](#two-sat), [`cses_giant_pizza`](#cses-giant-pizza) |
| [`graphs/state_puzzles.hpp`](../include/graphs/state_puzzles.hpp) · [Guide](reference/graphs/state_puzzles.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_state_puzzles`) | [`cses_swap_game`](#cses-swap-game), [`cses_water_containers_moves`](#cses-water-containers-moves), [`cses_water_containers_queries`](#cses-water-containers-queries), [`cses_letter_pair_move_game`](#cses-letter-pair-move-game) |
| [`graphs/strongly_connected_components.hpp`](../include/graphs/strongly_connected_components.hpp) · [Guide](reference/graphs/strongly_connected_components.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_graphs`) | [`scc`](#scc), [`cses_flight_routes_check`](#cses-flight-routes-check), [`cses_planets_and_kingdoms`](#cses-planets-and-kingdoms), [`cses_coin_collector`](#cses-coin-collector) |
| [`graphs/two_sat.hpp`](../include/graphs/two_sat.hpp) · [Guide](reference/graphs/two_sat.md) | [constraint_algorithms.cpp](../tests/constraint_algorithms.cpp) (`test_two_sat`, `test_deep_implications`) | [`two_sat`](#two-sat) |
| [`graphs/undirected_euler_vertices.hpp`](../include/graphs/undirected_euler_vertices.hpp) · [Guide](reference/graphs/undirected_euler_vertices.md) | [eulerian_and_rooted_trees.cpp](../tests/eulerian_and_rooted_trees.cpp) (`test_eulerian_trail`) | [`cses_mail_delivery`](#cses-mail-delivery) |
| [`graphs/unweighted_graph.hpp`](../include/graphs/unweighted_graph.hpp) · [Guide](reference/graphs/unweighted_graph.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_graphs`, `test_dag_longest_path`)<br>[routing_recipes.cpp](../tests/routing_recipes.cpp) (`test_multi_source_distances`, `test_graph_cycle`) | [`message_route`](#message-route), [`course_schedule`](#course-schedule), [`cses_longest_flight_route`](#cses-longest-flight-route), [`cses_monsters`](#cses-monsters), [`cses_labyrinth`](#cses-labyrinth), [`cses_round_trip`](#cses-round-trip), [`cses_round_trip_ii`](#cses-round-trip-ii), [`cses_game_routes`](#cses-game-routes), [`cses_tree_diameter`](#cses-tree-diameter) |
| [`graphs/vertex_biconnected_blocks.hpp`](../include/graphs/vertex_biconnected_blocks.hpp) · [Guide](reference/graphs/vertex_biconnected_blocks.md) | [tree_connectivity.cpp](../tests/tree_connectivity.cpp) (`test_biconnectivity`, `test_long_chain`) | [`biconnected_components`](#biconnected-components), [`two_edge_connected_components`](#two-edge-connected-components) |
| [`graphs/vertex_blocks.hpp`](../include/graphs/vertex_blocks.hpp) · [Guide](reference/graphs/vertex_blocks.md) | [tree_connectivity.cpp](../tests/tree_connectivity.cpp) (`test_vertex_blocks`) | [`biconnected_components`](#biconnected-components) |
| [`graphs/zero_one_bfs.hpp`](../include/graphs/zero_one_bfs.hpp) · [Guide](reference/graphs/zero_one_bfs.md) | [core_contest_patterns.cpp](../tests/core_contest_patterns.cpp) (`test_zero_one_bfs`) | [`atcoder_wizard_in_maze`](#atcoder-wizard-in-maze), [`atcoder_crystal_switches`](#atcoder-crystal-switches) |
| [`interactive/protocol_algorithms.hpp`](../include/interactive/protocol_algorithms.hpp) · [Guide](reference/interactive/protocol_algorithms.md) | [cses_interactive_algorithms.cpp](../tests/cses_interactive_algorithms.cpp) (`test_interactive_channel`, `test_hidden_searches`, `test_scores_and_chairs`, `test_inversion_feedback`) | [`cses_colored_chairs`](#cses-colored-chairs), [`cses_hidden_integer`](#cses-hidden-integer), [`cses_hidden_permutation`](#cses-hidden-permutation), [`cses_inversion_sorting`](#cses-inversion-sorting), [`cses_k_th_highest_score`](#cses-k-th-highest-score), [`cses_permuted_binary_strings`](#cses-permuted-binary-strings) |
| [`introductory/constructive_sequences.hpp`](../include/introductory/constructive_sequences.hpp) · [Guide](reference/introductory/constructive_sequences.md) | [cses_intro_structures.cpp](../tests/cses_intro_structures.cpp) (`test_constructive_sequences`) | [`cses_gray_code`](#cses-gray-code), [`cses_permutations`](#cses-permutations), [`cses_raab_game_i`](#cses-raab-game-i), [`cses_tower_of_hanoi`](#cses-tower-of-hanoi), [`cses_two_sets`](#cses-two-sets) |
| [`introductory/exhaustive_search.hpp`](../include/introductory/exhaustive_search.hpp) · [Guide](reference/introductory/exhaustive_search.md) | [cses_intro_structures.cpp](../tests/cses_intro_structures.cpp) (`test_exhaustive_search`)<br>[cses_advanced_structures.cpp](../tests/cses_advanced_structures.cpp) (`test_subset_target_counts`) | [`cses_apple_division`](#cses-apple-division), [`cses_chessboard_and_queens`](#cses-chessboard-and-queens), [`cses_grid_path_description`](#cses-grid-path-description), [`cses_meet_in_the_middle`](#cses-meet-in-the-middle) |
| [`introductory/grid_board_constructions.hpp`](../include/introductory/grid_board_constructions.hpp) · [Guide](reference/introductory/grid_board_constructions.md) | [cses_construction.cpp](../tests/cses_construction.cpp) (`test_grid_constructions`) | [`cses_distinct_sums_grid`](#cses-distinct-sums-grid), [`cses_filling_trominos`](#cses-filling-trominos) |
| [`introductory/grid_constructions.hpp`](../include/introductory/grid_constructions.hpp) · [Guide](reference/introductory/grid_constructions.md) | [cses_intro_structures.cpp](../tests/cses_intro_structures.cpp) (`test_grid_constructions`) | [`cses_grid_coloring_i`](#cses-grid-coloring-i), [`cses_knight_moves_grid`](#cses-knight-moves-grid), [`cses_mex_grid_construction`](#cses-mex-grid-construction), [`cses_two_knights`](#cses-two-knights) |
| [`introductory/integer_sequences.hpp`](../include/introductory/integer_sequences.hpp) · [Guide](reference/introductory/integer_sequences.md) | [cses_intro_structures.cpp](../tests/cses_intro_structures.cpp) (`test_integer_sequences`) | [`cses_coin_piles`](#cses-coin-piles), [`cses_digit_queries`](#cses-digit-queries), [`cses_increasing_array`](#cses-increasing-array), [`cses_missing_number`](#cses-missing-number), [`cses_number_spiral`](#cses-number-spiral), [`cses_trailing_zeros`](#cses-trailing-zeros), [`cses_weird_algorithm`](#cses-weird-algorithm) |
| [`mathematics/additional_counting.hpp`](../include/mathematics/additional_counting.hpp) · [Guide](reference/mathematics/additional_counting.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_additional_counting`) | [`cses_multiplication_table`](#cses-multiplication-table), [`cses_counting_lcm_arrays`](#cses-counting-lcm-arrays), [`cses_square_subsets`](#cses-square-subsets), [`cses_subsets_with_fixed_average`](#cses-subsets-with-fixed-average), [`cses_writing_numbers`](#cses-writing-numbers), [`cses_list_of_sums`](#cses-list-of-sums) |
| [`mathematics/binary_elimination.hpp`](../include/mathematics/binary_elimination.hpp) · [Guide](reference/mathematics/binary_elimination.md) | [binary_elimination.cpp](../tests/binary_elimination.cpp) (`test_binary_systems`, `test_binary_word_boundaries`) | [`inverse_matrix_mod_2`](#inverse-matrix-mod-2), [`matrix_rank_mod_2`](#matrix-rank-mod-2), [`system_of_linear_equations_mod_2`](#system-of-linear-equations-mod-2), [`matrix_det_mod_2`](#matrix-det-mod-2) |
| [`mathematics/binary_matrix_operations.hpp`](../include/mathematics/binary_matrix_operations.hpp) · [Guide](reference/mathematics/binary_matrix_operations.md) | [binary_elimination.cpp](../tests/binary_elimination.cpp) (`test_binary_product`, `test_binary_basis_intersection`) | [`intersection_of_f2_vector_spaces`](#intersection-of-f2-vector-spaces), [`matrix_product_mod_2`](#matrix-product-mod-2) |
| [`mathematics/binomial.hpp`](../include/mathematics/binomial.hpp) · [Guide](reference/mathematics/binomial.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_binomial`)<br>[catalog_references.cpp](../tests/catalog_references.cpp) (`test_binomial_pascal`) | [`combinations`](#combinations) |
| [`mathematics/combinatorial_distributions.hpp`](../include/mathematics/combinatorial_distributions.hpp) · [Guide](reference/mathematics/combinatorial_distributions.md) | [cses_counting.cpp](../tests/cses_counting.cpp) (`test_combinatorial_distributions`) | [`cses_tournament_graph_distribution`](#cses-tournament-graph-distribution), [`cses_functional_graph_distribution`](#cses-functional-graph-distribution) |
| [`mathematics/decimal_digit_removal.hpp`](../include/mathematics/decimal_digit_removal.hpp) · [Guide](reference/mathematics/decimal_digit_removal.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_decimal_digit_removal`) | [`cses_removing_digits_ii`](#cses-removing-digits-ii) |
| [`mathematics/divisibility_counts.hpp`](../include/mathematics/divisibility_counts.hpp) · [Guide](reference/mathematics/divisibility_counts.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_divisibility_counts`, `test_divisibility_convolution`) | [`cses_common_divisors`](#cses-common-divisors), [`cses_prime_multiples`](#cses-prime-multiples), [`cses_sum_of_divisors`](#cses-sum-of-divisors), [`gcd_convolution`](#gcd-convolution), [`lcm_convolution`](#lcm-convolution), [`enumerate_quotients`](#enumerate-quotients), [`sum_of_totient_function`](#sum-of-totient-function) |
| [`mathematics/exact_decimal_ratio.hpp`](../include/mathematics/exact_decimal_ratio.hpp) · [Guide](reference/mathematics/exact_decimal_ratio.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_exact_decimal_ratio`) | [`cses_candy_lottery`](#cses-candy-lottery), [`cses_dice_probability`](#cses-dice-probability), [`cses_inversion_probability`](#cses-inversion-probability) |
| [`mathematics/fixed_walk_cost.hpp`](../include/mathematics/fixed_walk_cost.hpp) · [Guide](reference/mathematics/fixed_walk_cost.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_fixed_walk_cost`) | [`cses_graph_paths_ii`](#cses-graph-paths-ii) |
| [`mathematics/four_squares.hpp`](../include/mathematics/four_squares.hpp) · [Guide](reference/mathematics/four_squares.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_four_squares`) | [`cses_sum_of_four_squares`](#cses-sum-of-four-squares) |
| [`mathematics/grid_counting.hpp`](../include/mathematics/grid_counting.hpp) · [Guide](reference/mathematics/grid_counting.md) | [cses_counting.cpp](../tests/cses_counting.cpp) (`test_grid_counting`) | [`cses_counting_bishops`](#cses-counting-bishops), [`cses_grid_paths_ii`](#cses-grid-paths-ii), [`cses_grid_completion`](#cses-grid-completion) |
| [`mathematics/impartial_games.hpp`](../include/mathematics/impartial_games.hpp) · [Guide](reference/mathematics/impartial_games.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_impartial_games`) | [`cses_another_game`](#cses-another-game), [`cses_grundys_game`](#cses-grundys-game), [`cses_nim_game_i`](#cses-nim-game-i), [`cses_nim_game_ii`](#cses-nim-game-ii), [`cses_stair_game`](#cses-stair-game), [`cses_stick_game`](#cses-stick-game) |
| [`mathematics/lattice_motion.hpp`](../include/mathematics/lattice_motion.hpp) · [Guide](reference/mathematics/lattice_motion.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_lattice_motion`) | [`cses_bouncing_ball_steps`](#cses-bouncing-ball-steps), [`cses_bouncing_ball_cycle`](#cses-bouncing-ball-cycle), [`cses_knight_moves_queries`](#cses-knight-moves-queries), [`cses_mex_grid_queries`](#cses-mex-grid-queries) |
| [`mathematics/modular_combinatorics.hpp`](../include/mathematics/modular_combinatorics.hpp) · [Guide](reference/mathematics/modular_combinatorics.md) | [cses_counting.cpp](../tests/cses_counting.cpp) (`test_modular_combinatorics`) | [`cses_counting_sequences`](#cses-counting-sequences) |
| [`mathematics/modular_elimination.hpp`](../include/mathematics/modular_elimination.hpp) · [Guide](reference/mathematics/modular_elimination.md) | [modular_elimination.cpp](../tests/modular_elimination.cpp) (`test_modular_system`, `test_modular_determinants`, `test_modular_inversion`) | [`system_of_linear_equations`](#system-of-linear-equations), [`matrix_rank`](#matrix-rank), [`matrix_det`](#matrix-det), [`matrix_det_arbitrary_mod`](#matrix-det-arbitrary-mod), [`inverse_matrix`](#inverse-matrix), [`cses_system_of_linear_equations`](#cses-system-of-linear-equations), [`counting_spanning_tree_directed`](#counting-spanning-tree-directed), [`counting_spanning_tree_undirected`](#counting-spanning-tree-undirected), [`counting_eulerian_circuits`](#counting-eulerian-circuits) |
| [`mathematics/modular_matrix.hpp`](../include/mathematics/modular_matrix.hpp) · [Guide](reference/mathematics/modular_matrix.md) | [core_contest_patterns.cpp](../tests/core_contest_patterns.cpp) (`test_modular_matrix`) | [`pow_of_matrix`](#pow-of-matrix), [`cses_graph_paths_i`](#cses-graph-paths-i), [`cses_fibonacci_numbers`](#cses-fibonacci-numbers), [`cses_throwing_dice`](#cses-throwing-dice), [`matrix_product`](#matrix-product) |
| [`mathematics/modular_power.hpp`](../include/mathematics/modular_power.hpp) · [Guide](reference/mathematics/modular_power.md) | [lazy_and_convolution.cpp](../tests/lazy_and_convolution.cpp) (`test_modular_convolution_small`) | [`inv_of_formal_power_series`](#inv-of-formal-power-series), [`cses_counting_grids`](#cses-counting-grids), [`cses_counting_necklaces`](#cses-counting-necklaces), [`cses_divisor_analysis`](#cses-divisor-analysis), [`cses_exponentiation`](#cses-exponentiation), [`cses_exponentiation_ii`](#cses-exponentiation-ii), [`cses_permutation_rounds`](#cses-permutation-rounds), [`cses_bit_strings`](#cses-bit-strings), [`cses_eulerian_subgraphs`](#cses-eulerian-subgraphs), [`stirling_number_of_the_second_kind`](#stirling-number-of-the-second-kind) |
| [`mathematics/permutation_counting.hpp`](../include/mathematics/permutation_counting.hpp) · [Guide](reference/mathematics/permutation_counting.md) | [cses_counting.cpp](../tests/cses_counting.cpp) (`test_permutation_counting`) | [`cses_raab_game_ii`](#cses-raab-game-ii), [`cses_permutation_inversions`](#cses-permutation-inversions), [`cses_counting_permutations`](#cses-counting-permutations), [`cses_counting_reorders`](#cses-counting-reorders), [`cses_collecting_numbers_distribution`](#cses-collecting-numbers-distribution) |
| [`mathematics/permutation_index.hpp`](../include/mathematics/permutation_index.hpp) · [Guide](reference/mathematics/permutation_index.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_permutation_index`) | [`cses_christmas_party`](#cses-christmas-party), [`cses_josephus_queries`](#cses-josephus-queries), [`cses_permutation_order`](#cses-permutation-order), [`montmort_number_mod`](#montmort-number-mod) |
| [`mathematics/prime_binomial.hpp`](../include/mathematics/prime_binomial.hpp) · [Guide](reference/mathematics/prime_binomial.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_prime_binomial`) | [`binomial_coefficient_prime_mod`](#binomial-coefficient-prime-mod), [`cses_binomial_coefficients`](#cses-binomial-coefficients), [`cses_bracket_sequences_i`](#cses-bracket-sequences-i), [`cses_bracket_sequences_ii`](#cses-bracket-sequences-ii), [`cses_creating_strings_ii`](#cses-creating-strings-ii), [`cses_distributing_apples`](#cses-distributing-apples), [`bell_number`](#bell-number), [`stirling_number_of_the_second_kind`](#stirling-number-of-the-second-kind), [`shift_of_sampling_points_of_polynomial`](#shift-of-sampling-points-of-polynomial), [`stirling_number_of_the_first_kind_fixed_k`](#stirling-number-of-the-first-kind-fixed-k), [`stirling_number_of_the_second_kind_fixed_k`](#stirling-number-of-the-second-kind-fixed-k), [`prefix_sum_of_binomial_coefficient`](#prefix-sum-of-binomial-coefficient), [`sharp_p_subset_sum`](#sharp-p-subset-sum) |
| [`mathematics/prime_sieve.hpp`](../include/mathematics/prime_sieve.hpp) · [Guide](reference/mathematics/prime_sieve.md) | [coverage_gaps.cpp](../tests/coverage_gaps.cpp) (`test_prime_sieve`) | [`cses_counting_divisors`](#cses-counting-divisors), [`cses_counting_coprime_pairs`](#cses-counting-coprime-pairs), [`cses_counting_necklaces`](#cses-counting-necklaces), [`cses_inversion_probability`](#cses-inversion-probability), [`cses_next_prime`](#cses-next-prime), [`cses_permutation_rounds`](#cses-permutation-rounds), [`cses_triangle_number_sums`](#cses-triangle-number-sums), [`enumerate_primes`](#enumerate-primes), [`sum_of_totient_function`](#sum-of-totient-function) |
| [`mathematics/random_walk_occupancy.hpp`](../include/mathematics/random_walk_occupancy.hpp) · [Guide](reference/mathematics/random_walk_occupancy.md) | [cses_mathematics_structures.cpp](../tests/cses_mathematics_structures.cpp) (`test_random_walk_occupancy`) | [`cses_moving_robots`](#cses-moving-robots) |
| [`mathematics/real_linear_system.hpp`](../include/mathematics/real_linear_system.hpp) · [Guide](reference/mathematics/real_linear_system.md) | [real_linear_programs.cpp](../tests/real_linear_programs.cpp) (`test_real_systems`) | [`road_times`](#road-times) |
| [`mathematics/simplex.hpp`](../include/mathematics/simplex.hpp) · [Guide](reference/mathematics/simplex.md) | [real_linear_programs.cpp](../tests/real_linear_programs.cpp) (`test_simplex_statuses`, `test_simplex_against_vertices`) | [`cheese_if_you_please`](#cheese-if-you-please), [`road_times`](#road-times) |
| [`mathematics/simplex_value.hpp`](../include/mathematics/simplex_value.hpp) · [Guide](reference/mathematics/simplex_value.md) | [real_linear_programs.cpp](../tests/real_linear_programs.cpp) (`test_simplex_value`) | [`cheese_if_you_please`](#cheese-if-you-please) |
| [`mathematics/xor_basis.hpp`](../include/mathematics/xor_basis.hpp) · [Guide](reference/mathematics/xor_basis.md) | [cses_bitwise_structures.cpp](../tests/cses_bitwise_structures.cpp) (`test_xor_basis`) | [`cses_k_subset_xors`](#cses-k-subset-xors), [`cses_maximum_xor_subset`](#cses-maximum-xor-subset), [`cses_number_of_subset_xors`](#cses-number-of-subset-xors) |
| [`numerical-algorithms/bitwise_convolution.hpp`](../include/numerical-algorithms/bitwise_convolution.hpp) · [Guide](reference/numerical-algorithms/bitwise_convolution.md) | [search_and_transforms.cpp](../tests/search_and_transforms.cpp) (`test_bitwise_convolution`) | [`bitwise_and_convolution`](#bitwise-and-convolution), [`bitwise_xor_convolution`](#bitwise-xor-convolution) |
| [`numerical-algorithms/convolution.hpp`](../include/numerical-algorithms/convolution.hpp) · [Guide](reference/numerical-algorithms/convolution.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_convolution`)<br>[catalog_references.cpp](../tests/catalog_references.cpp) (`test_fft_judge_scale`) | [`fft_polynomial_product`](#fft-polynomial-product) |
| [`numerical-algorithms/convolution_998244353.hpp`](../include/numerical-algorithms/convolution_998244353.hpp) · [Guide](reference/numerical-algorithms/convolution_998244353.md) | [lazy_and_convolution.cpp](../tests/lazy_and_convolution.cpp) (`test_convolution_998244353`) | [`convolution_mod`](#convolution-mod) |
| [`numerical-algorithms/formal_power_series.hpp`](../include/numerical-algorithms/formal_power_series.hpp) · [Guide](reference/numerical-algorithms/formal_power_series.md) | [geometry_series_palindromes.cpp](../tests/geometry_series_palindromes.cpp) (`test_series_inverse`)<br>[formal_power_series.cpp](../tests/formal_power_series.cpp) (`test_formal_series_operations`)<br>[advanced_polynomials.cpp](../tests/advanced_polynomials.cpp) (`test_series_square_root`) | [`inv_of_formal_power_series`](#inv-of-formal-power-series), [`log_of_formal_power_series`](#log-of-formal-power-series), [`exp_of_formal_power_series`](#exp-of-formal-power-series), [`pow_of_formal_power_series`](#pow-of-formal-power-series), [`sqrt_of_formal_power_series`](#sqrt-of-formal-power-series), [`partition_function`](#partition-function), [`bell_number`](#bell-number), [`stirling_number_of_the_first_kind_fixed_k`](#stirling-number-of-the-first-kind-fixed-k), [`stirling_number_of_the_second_kind_fixed_k`](#stirling-number-of-the-second-kind-fixed-k), [`sharp_p_subset_sum`](#sharp-p-subset-sum) |
| [`numerical-algorithms/formal_series_composition.hpp`](../include/numerical-algorithms/formal_series_composition.hpp) · [Guide](reference/numerical-algorithms/formal_series_composition.md) | [advanced_polynomials.cpp](../tests/advanced_polynomials.cpp) (`test_series_composition`) | [`composition_of_formal_power_series_large`](#composition-of-formal-power-series-large), [`compositional_inverse_of_formal_power_series_large`](#compositional-inverse-of-formal-power-series-large), [`composition_of_formal_power_series`](#composition-of-formal-power-series), [`compositional_inverse_of_formal_power_series`](#compositional-inverse-of-formal-power-series) |
| [`numerical-algorithms/linear_recurrence.hpp`](../include/numerical-algorithms/linear_recurrence.hpp) · [Guide](reference/numerical-algorithms/linear_recurrence.md) | [linear_recurrence.cpp](../tests/linear_recurrence.cpp) (`test_linear_recurrence`, `test_linear_recurrence_against_dp`) | [`find_linear_recurrence`](#find-linear-recurrence), [`kth_term_of_linearly_recurrent_sequence`](#kth-term-of-linearly-recurrent-sequence) |
| [`numerical-algorithms/mask_transforms.hpp`](../include/numerical-algorithms/mask_transforms.hpp) · [Guide](reference/numerical-algorithms/mask_transforms.md) | [cses_bitwise_structures.cpp](../tests/cses_bitwise_structures.cpp) (`test_mask_transforms`) | [`cses_and_subset_count`](#cses-and-subset-count), [`cses_counting_bits`](#cses-counting-bits), [`cses_sos_bit_problem`](#cses-sos-bit-problem) |
| [`numerical-algorithms/modular_convolution.hpp`](../include/numerical-algorithms/modular_convolution.hpp) · [Guide](reference/numerical-algorithms/modular_convolution.md) | [lazy_and_convolution.cpp](../tests/lazy_and_convolution.cpp) (`test_modular_convolution_small`, `test_modular_convolution_constraint_scale`)<br>[cses_advanced_structures.cpp](../tests/cses_advanced_structures.cpp) (`test_bounded_exact_convolution`) | [`convolution_mod`](#convolution-mod), [`convolution_mod_1000000007`](#convolution-mod-1000000007), [`cses_apples_and_bananas`](#cses-apples-and-bananas), [`cses_one_bit_positions`](#cses-one-bit-positions), [`cses_signal_processing`](#cses-signal-processing), [`product_of_polynomial_sequence`](#product-of-polynomial-sequence), [`frequency_table_of_tree_distance`](#frequency-table-of-tree-distance), [`stirling_number_of_the_second_kind`](#stirling-number-of-the-second-kind), [`wildcard_pattern_matching`](#wildcard-pattern-matching), [`shift_of_sampling_points_of_polynomial`](#shift-of-sampling-points-of-polynomial), [`stirling_number_of_the_first_kind`](#stirling-number-of-the-first-kind) |
| [`numerical-algorithms/multipoint_evaluation.hpp`](../include/numerical-algorithms/multipoint_evaluation.hpp) · [Guide](reference/numerical-algorithms/multipoint_evaluation.md) | [multipoint_evaluation.cpp](../tests/multipoint_evaluation.cpp) (`test_multipoint_against_horner`, `test_multipoint_sparse_at_scale`, `test_interpolation_against_horner`, `test_geometric_points`, `test_newton_basis`) | [`multipoint_evaluation`](#multipoint-evaluation), [`polynomial_interpolation`](#polynomial-interpolation), [`multipoint_evaluation_on_geometric_sequence`](#multipoint-evaluation-on-geometric-sequence), [`polynomial_interpolation_on_geometric_sequence`](#polynomial-interpolation-on-geometric-sequence), [`conversion_from_monomial_basis_to_newton_basis`](#conversion-from-monomial-basis-to-newton-basis) |
| [`numerical-algorithms/packed_counts.hpp`](../include/numerical-algorithms/packed_counts.hpp) · [Guide](reference/numerical-algorithms/packed_counts.md) | [cses_advanced_structures.cpp](../tests/cses_advanced_structures.cpp) (`test_packed_counts`) | [`cses_corner_subgrid_check`](#cses-corner-subgrid-check), [`cses_corner_subgrid_count`](#cses-corner-subgrid-count), [`cses_hamming_distance`](#cses-hamming-distance) |
| [`numerical-algorithms/polynomial_arithmetic.hpp`](../include/numerical-algorithms/polynomial_arithmetic.hpp) · [Guide](reference/numerical-algorithms/polynomial_arithmetic.md) | [advanced_polynomials.cpp](../tests/advanced_polynomials.cpp) (`test_polynomial_arithmetic`) | [`polynomial_taylor_shift`](#polynomial-taylor-shift), [`division_of_polynomials`](#division-of-polynomials) |
| [`numerical-algorithms/polynomial_summation.hpp`](../include/numerical-algorithms/polynomial_summation.hpp) · [Guide](reference/numerical-algorithms/polynomial_summation.md) | [formal_power_series.cpp](../tests/formal_power_series.cpp) (`test_polynomial_summation`) | [`bernoulli_number`](#bernoulli-number), [`prefix_sum_of_polynomial`](#prefix-sum-of-polynomial) |
| [`numerical-algorithms/sparse_formal_power_series.hpp`](../include/numerical-algorithms/sparse_formal_power_series.hpp) · [Guide](reference/numerical-algorithms/sparse_formal_power_series.md) | [formal_power_series.cpp](../tests/formal_power_series.cpp) (`test_sparse_formal_power_series`, `test_sparse_series_powers_and_roots`) | [`inv_of_formal_power_series_sparse`](#inv-of-formal-power-series-sparse), [`log_of_formal_power_series_sparse`](#log-of-formal-power-series-sparse), [`exp_of_formal_power_series_sparse`](#exp-of-formal-power-series-sparse), [`pow_of_formal_power_series_sparse`](#pow-of-formal-power-series-sparse), [`sqrt_of_formal_power_series_sparse`](#sqrt-of-formal-power-series-sparse) |
| [`numerical-algorithms/subset_and_substring_distributions.hpp`](../include/numerical-algorithms/subset_and_substring_distributions.hpp) · [Guide](reference/numerical-algorithms/subset_and_substring_distributions.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_subset_and_substring_distributions`) | [`cses_bit_substrings`](#cses-bit-substrings), [`cses_gcd_subsets`](#cses-gcd-subsets) |
| [`numerical-algorithms/subset_convolution.hpp`](../include/numerical-algorithms/subset_convolution.hpp) · [Guide](reference/numerical-algorithms/subset_convolution.md) | [range_clamps_and_subset_convolution.cpp](../tests/range_clamps_and_subset_convolution.cpp) (`test_subset_convolution`, `test_set_power_series`) | [`subset_convolution`](#subset-convolution), [`exp_of_set_power_series`](#exp-of-set-power-series), [`log_of_set_power_series`](#log-of-set-power-series) |
| [`numerical-algorithms/xor_pyramid.hpp`](../include/numerical-algorithms/xor_pyramid.hpp) · [Guide](reference/numerical-algorithms/xor_pyramid.md) | [cses_bitwise_structures.cpp](../tests/cses_bitwise_structures.cpp) (`test_xor_pyramid`) | [`cses_xor_pyramid_diagonal`](#cses-xor-pyramid-diagonal), [`cses_xor_pyramid_peak`](#cses-xor-pyramid-peak), [`cses_xor_pyramid_row`](#cses-xor-pyramid-row) |
| [`sorting-searching/interval_array_counts.hpp`](../include/sorting-searching/interval_array_counts.hpp) · [Guide](reference/sorting-searching/interval_array_counts.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_interval_array_counts`) | [`cses_distinct_values_sum`](#cses-distinct-values-sum), [`cses_distinct_values_splits`](#cses-distinct-values-splits), [`cses_advertisement`](#cses-advertisement), [`cses_maximum_building_i`](#cses-maximum-building-i), [`cses_cyclic_array`](#cses-cyclic-array) |
| [`sorting-searching/interval_containment.hpp`](../include/sorting-searching/interval_containment.hpp) · [Guide](reference/sorting-searching/interval_containment.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_interval_containment`) | [`cses_nested_ranges_check`](#cses-nested-ranges-check), [`cses_nested_ranges_count`](#cses-nested-ranges-count) |
| [`sorting-searching/monotone_search.hpp`](../include/sorting-searching/monotone_search.hpp) · [Guide](reference/sorting-searching/monotone_search.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_monotone_search`) | [`cses_array_division`](#cses-array-division), [`cses_factory_machines`](#cses-factory-machines), [`cses_nearest_smaller_values`](#cses-nearest-smaller-values), [`kth_root_integer`](#kth-root-integer) |
| [`sorting-searching/ordered_updates.hpp`](../include/sorting-searching/ordered_updates.hpp) · [Guide](reference/sorting-searching/ordered_updates.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_ordered_updates`) | [`cses_collecting_numbers`](#cses-collecting-numbers), [`cses_collecting_numbers_ii`](#cses-collecting-numbers-ii), [`cses_concert_tickets`](#cses-concert-tickets), [`cses_josephus_problem_i`](#cses-josephus-problem-i), [`cses_josephus_problem_ii`](#cses-josephus-problem-ii), [`cses_traffic_lights`](#cses-traffic-lights) |
| [`sorting-searching/partition_optimization.hpp`](../include/sorting-searching/partition_optimization.hpp) · [Guide](reference/sorting-searching/partition_optimization.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_partition_optimization`) | [`cses_increasing_array_ii`](#cses-increasing-array-ii), [`cses_food_division`](#cses-food-division), [`cses_programmers_and_artists`](#cses-programmers-and-artists), [`cses_minimum_cost_pairs`](#cses-minimum-cost-pairs), [`cses_stick_divisions`](#cses-stick-divisions), [`cses_stick_difference`](#cses-stick-difference) |
| [`sorting-searching/permutation_constructions.hpp`](../include/sorting-searching/permutation_constructions.hpp) · [Guide](reference/sorting-searching/permutation_constructions.md) | [cses_construction.cpp](../tests/cses_construction.cpp) (`test_permutation_constructions`) | [`cses_inverse_inversions`](#cses-inverse-inversions), [`cses_monotone_subsequences`](#cses-monotone-subsequences), [`cses_third_permutation`](#cses-third-permutation), [`cses_permutation_prime_sums`](#cses-permutation-prime-sums) |
| [`sorting-searching/permutation_sort_witnesses.hpp`](../include/sorting-searching/permutation_sort_witnesses.hpp) · [Guide](reference/sorting-searching/permutation_sort_witnesses.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_permutation_sort_witnesses`) | [`cses_swap_round_sorting`](#cses-swap-round-sorting), [`cses_reversal_sorting`](#cses-reversal-sorting), [`cses_two_stacks_sorting`](#cses-two-stacks-sorting) |
| [`sorting-searching/permutation_tools.hpp`](../include/sorting-searching/permutation_tools.hpp) · [Guide](reference/sorting-searching/permutation_tools.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_permutation_tools`) | [`cses_beautiful_permutation_ii`](#cses-beautiful-permutation-ii), [`cses_bubble_sort_rounds_i`](#cses-bubble-sort-rounds-i), [`cses_bubble_sort_rounds_ii`](#cses-bubble-sort-rounds-ii), [`cses_pyramid_array`](#cses-pyramid-array), [`cses_permutation_subsequence`](#cses-permutation-subsequence), [`cses_sorting_methods`](#cses-sorting-methods) |
| [`sorting-searching/prefix_averages.hpp`](../include/sorting-searching/prefix_averages.hpp) · [Guide](reference/sorting-searching/prefix_averages.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_prefix_averages`) | [`cses_maximum_average_subarrays`](#cses-maximum-average-subarrays), [`cses_two_array_average`](#cses-two-array-average) |
| [`sorting-searching/scheduling.hpp`](../include/sorting-searching/scheduling.hpp) · [Guide](reference/sorting-searching/scheduling.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_scheduling`) | [`cses_movie_festival`](#cses-movie-festival), [`cses_movie_festival_ii`](#cses-movie-festival-ii), [`cses_reading_books`](#cses-reading-books), [`cses_restaurant_customers`](#cses-restaurant-customers), [`cses_room_allocation`](#cses-room-allocation), [`cses_tasks_and_deadlines`](#cses-tasks-and-deadlines) |
| [`sorting-searching/sliding_histogram_area.hpp`](../include/sorting-searching/sliding_histogram_area.hpp) · [Guide](reference/sorting-searching/sliding_histogram_area.md) | [cses_window_structures.cpp](../tests/cses_window_structures.cpp) (`test_sliding_histogram_area`) | [`cses_sliding_window_advertisement`](#cses-sliding-window-advertisement) |
| [`sorting-searching/sorted_greedy.hpp`](../include/sorting-searching/sorted_greedy.hpp) · [Guide](reference/sorting-searching/sorted_greedy.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_sorted_greedy`) | [`cses_apartments`](#cses-apartments), [`cses_distinct_numbers`](#cses-distinct-numbers), [`cses_distinct_values_subsequences`](#cses-distinct-values-subsequences), [`cses_ferris_wheel`](#cses-ferris-wheel), [`cses_missing_coin_sum`](#cses-missing-coin-sum), [`cses_stick_lengths`](#cses-stick-lengths), [`cses_towers`](#cses-towers) |
| [`sorting-searching/subarray_search.hpp`](../include/sorting-searching/subarray_search.hpp) · [Guide](reference/sorting-searching/subarray_search.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_subarray_search`) | [`cses_distinct_values_subarrays`](#cses-distinct-values-subarrays), [`cses_distinct_values_subarrays_ii`](#cses-distinct-values-subarrays-ii), [`cses_maximum_subarray_sum`](#cses-maximum-subarray-sum), [`cses_maximum_subarray_sum_ii`](#cses-maximum-subarray-sum-ii), [`cses_playlist`](#cses-playlist), [`cses_subarray_divisibility`](#cses-subarray-divisibility), [`cses_subarray_sums_i`](#cses-subarray-sums-i), [`cses_subarray_sums_ii`](#cses-subarray-sums-ii) |
| [`sorting-searching/subset_sum_enumeration.hpp`](../include/sorting-searching/subset_sum_enumeration.hpp) · [Guide](reference/sorting-searching/subset_sum_enumeration.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_subset_sum_enumeration`) | [`cses_k_subset_sums_i`](#cses-k-subset-sums-i), [`cses_k_subset_sums_ii`](#cses-k-subset-sums-ii), [`cses_same_sum_subsets`](#cses-same-sum-subsets) |
| [`sorting-searching/sum_witnesses.hpp`](../include/sorting-searching/sum_witnesses.hpp) · [Guide](reference/sorting-searching/sum_witnesses.md) | [cses_sorting_structures.cpp](../tests/cses_sorting_structures.cpp) (`test_sum_witnesses`) | [`cses_sum_of_four_values`](#cses-sum-of-four-values), [`cses_sum_of_three_values`](#cses-sum-of-three-values), [`cses_sum_of_two_values`](#cses-sum-of-two-values) |
| [`sorting-searching/xor_subarrays.hpp`](../include/sorting-searching/xor_subarrays.hpp) · [Guide](reference/sorting-searching/xor_subarrays.md) | [cses_bitwise_structures.cpp](../tests/cses_bitwise_structures.cpp) (`test_xor_subarrays`) | [`cses_all_subarray_xors`](#cses-all-subarray-xors), [`cses_maximum_xor_subarray`](#cses-maximum-xor-subarray) |
| [`strings/aho_corasick.hpp`](../include/strings/aho_corasick.hpp) · [Guide](reference/strings/aho_corasick.md) | [advanced_algorithms.cpp](../tests/advanced_algorithms.cpp) (`test_aho_corasick`, `test_aho_corasick_at_scale`) | [`aho_corasick`](#aho-corasick), [`cses_word_combinations`](#cses-word-combinations) |
| [`strings/balanced_substrings.hpp`](../include/strings/balanced_substrings.hpp) · [Guide](reference/strings/balanced_substrings.md) | [cses_additional_i.cpp](../tests/cses_additional_i.cpp) (`test_balanced_substrings`) | [`cses_shortest_subsequence`](#cses-shortest-subsequence), [`cses_special_substrings`](#cses-special-substrings) |
| [`strings/distinct_subsequences.hpp`](../include/strings/distinct_subsequences.hpp) · [Guide](reference/strings/distinct_subsequences.md) | [cses_string_structures.cpp](../tests/cses_string_structures.cpp) (`test_distinct_subsequences`) | [`cses_distinct_subsequences`](#cses-distinct-subsequences), [`number_of_subsequences`](#number-of-subsequences) |
| [`strings/inverse_burrows_wheeler.hpp`](../include/strings/inverse_burrows_wheeler.hpp) · [Guide](reference/strings/inverse_burrows_wheeler.md) | [cses_string_structures.cpp](../tests/cses_string_structures.cpp) (`test_inverse_burrows_wheeler`) | [`cses_string_transform`](#cses-string-transform) |
| [`strings/minimum_rotation.hpp`](../include/strings/minimum_rotation.hpp) · [Guide](reference/strings/minimum_rotation.md) | [compact_sequence_algorithms.cpp](../tests/compact_sequence_algorithms.cpp) (`test_minimum_rotation`) | [`cses_minimal_rotation`](#cses-minimal-rotation) |
| [`strings/palindrome_lengths.hpp`](../include/strings/palindrome_lengths.hpp) · [Guide](reference/strings/palindrome_lengths.md) | [core_contest_patterns.cpp](../tests/core_contest_patterns.cpp) (`test_palindrome_lengths`) | [`enumerate_palindromes`](#enumerate-palindromes) |
| [`strings/palindrome_radii.hpp`](../include/strings/palindrome_radii.hpp) · [Guide](reference/strings/palindrome_radii.md) | [core_contest_patterns.cpp](../tests/core_contest_patterns.cpp) (`test_palindrome_radii`) | [`enumerate_palindromes`](#enumerate-palindromes), [`cses_longest_palindrome`](#cses-longest-palindrome) |
| [`strings/palindromic_tree.hpp`](../include/strings/palindromic_tree.hpp) · [Guide](reference/strings/palindromic_tree.md) | [geometry_series_palindromes.cpp](../tests/geometry_series_palindromes.cpp) (`test_palindromic_tree`) | [`timus_palindromes`](#timus-palindromes), [`eertree`](#eertree), [`cses_all_palindromes`](#cses-all-palindromes) |
| [`strings/pattern_matching.hpp`](../include/strings/pattern_matching.hpp) · [Guide](reference/strings/pattern_matching.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_strings_and_lis`) | [`string_matching`](#string-matching), [`cses_finding_borders`](#cses-finding-borders), [`cses_required_substring`](#cses-required-substring), [`cses_string_functions`](#cses-string-functions), [`codeforces_prefixes_and_suffixes`](#codeforces-prefixes-and-suffixes) |
| [`strings/pattern_occurrences.hpp`](../include/strings/pattern_occurrences.hpp) · [Guide](reference/strings/pattern_occurrences.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_strings_and_lis`) | [`string_matching`](#string-matching) |
| [`strings/string_reordering.hpp`](../include/strings/string_reordering.hpp) · [Guide](reference/strings/string_reordering.md) | [cses_intro_structures.cpp](../tests/cses_intro_structures.cpp) (`test_string_reordering`) | [`cses_creating_strings`](#cses-creating-strings), [`cses_palindrome_reorder`](#cses-palindrome-reorder), [`cses_repetitions`](#cses-repetitions), [`cses_string_reorder`](#cses-string-reorder) |
| [`strings/subsequence_construction.hpp`](../include/strings/subsequence_construction.hpp) · [Guide](reference/strings/subsequence_construction.md) | [cses_additional_ii.cpp](../tests/cses_additional_ii.cpp) (`test_binary_subsequence_construction`) | [`cses_binary_subsequences`](#cses-binary-subsequences) |
| [`strings/suffix_array.hpp`](../include/strings/suffix_array.hpp) · [Guide](reference/strings/suffix_array.md) | [algorithms.cpp](../tests/algorithms.cpp) (`test_suffix_array`, `test_suffix_array_random_bytes`)<br>[contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_strings_and_lis`)<br>[cses_string_structures.cpp](../tests/cses_string_structures.cpp) (`test_lowercase_string_from_suffix_array`) | [`number_of_substrings`](#number-of-substrings), [`suffixarray`](#suffixarray), [`cses_repeating_substring`](#cses-repeating-substring), [`cses_inverse_suffix_array`](#cses-inverse-suffix-array), [`cses_substring_order_i`](#cses-substring-order-i), [`cses_substring_distribution`](#cses-substring-distribution), [`longest_common_substring`](#longest-common-substring), [`lyndon_factorization`](#lyndon-factorization) |
| [`strings/suffix_automaton.hpp`](../include/strings/suffix_automaton.hpp) · [Guide](reference/strings/suffix_automaton.md) | [search_and_transforms.cpp](../tests/search_and_transforms.cpp) (`test_suffix_automaton`)<br>[cses_string_structures.cpp](../tests/cses_string_structures.cpp) (`test_suffix_automaton_order_and_positions`) | [`cses_counting_patterns`](#cses-counting-patterns), [`cses_finding_patterns`](#cses-finding-patterns), [`cses_pattern_positions`](#cses-pattern-positions), [`cses_distinct_substrings`](#cses-distinct-substrings), [`cses_substring_order_ii`](#cses-substring-order-ii) |
| [`strings/suffix_index.hpp`](../include/strings/suffix_index.hpp) · [Guide](reference/strings/suffix_index.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_strings_and_lis`) | [`suffixarray`](#suffixarray), [`number_of_substrings`](#number-of-substrings) |
| [`strings/z_function.hpp`](../include/strings/z_function.hpp) · [Guide](reference/strings/z_function.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_strings_and_lis`) | [`zalgorithm`](#zalgorithm), [`cses_finding_periods`](#cses-finding-periods), [`cses_string_functions`](#cses-string-functions) |
| [`trees/cartesian_tree.hpp`](../include/trees/cartesian_tree.hpp) · [Guide](reference/trees/cartesian_tree.md) | [compact_sequence_algorithms.cpp](../tests/compact_sequence_algorithms.cpp) (`test_cartesian_tree`) | [`cartesian_tree`](#cartesian-tree) |
| [`trees/centroid_decomposition.hpp`](../include/trees/centroid_decomposition.hpp) · [Guide](reference/trees/centroid_decomposition.md) | [advanced_algorithms.cpp](../tests/advanced_algorithms.cpp) (`test_centroid_decomposition`, `test_centroid_decomposition_at_scale`) | [`fixed_length_paths`](#fixed-length-paths), [`cses_fixed_length_paths_ii`](#cses-fixed-length-paths-ii), [`frequency_table_of_tree_distance`](#frequency-table-of-tree-distance) |
| [`trees/heavy_light.hpp`](../include/trees/heavy_light.hpp) · [Guide](reference/trees/heavy_light.md) | [tree_connectivity.cpp](../tests/tree_connectivity.cpp) (`test_heavy_light`, `test_long_chain`) | [`vertex_add_path_sum`](#vertex-add-path-sum), [`vertex_add_subtree_sum`](#vertex-add-subtree-sum), [`vertex_set_path_composite`](#vertex-set-path-composite) |
| [`trees/heavy_path_layout.hpp`](../include/trees/heavy_path_layout.hpp) · [Guide](reference/trees/heavy_path_layout.md) | [tree_connectivity.cpp](../tests/tree_connectivity.cpp) (`test_heavy_light`, `test_long_chain`) | [`vertex_add_path_sum`](#vertex-add-path-sum), [`vertex_add_subtree_sum`](#vertex-add-subtree-sum), [`vertex_set_path_composite`](#vertex-set-path-composite), [`cses_subordinates`](#cses-subordinates), [`cses_tree_matching`](#cses-tree-matching), [`cses_counting_paths`](#cses-counting-paths), [`cses_subtree_queries`](#cses-subtree-queries), [`cses_path_queries`](#cses-path-queries), [`cses_path_queries_ii`](#cses-path-queries-ii), [`cses_distinct_colors`](#cses-distinct-colors), [`cses_finding_a_centroid`](#cses-finding-a-centroid), [`point_set_tree_path_composite_sum_fixed_root`](#point-set-tree-path-composite-sum-fixed-root) |
| [`trees/link_cut_tree.hpp`](../include/trees/link_cut_tree.hpp) · [Guide](reference/trees/link_cut_tree.md) | [dynamic_trees_and_static_ranges.cpp](../tests/dynamic_trees_and_static_ranges.cpp) (`test_link_cut_tree`, `test_link_cut_tree_at_scale`)<br>[eulerian_and_rooted_trees.cpp](../tests/eulerian_and_rooted_trees.cpp) (`test_rooted_link_cut_tree`, `test_rooted_link_cut_tree_at_scale`)<br>[lazy_treap_and_link_cut.cpp](../tests/lazy_treap_and_link_cut.cpp) (`test_lazy_link_cut`, `test_lazy_link_cut_at_scale`)<br>[position_dependent_lazy.cpp](../tests/position_dependent_lazy.cpp) (`test_position_dependent_link_cut`, `test_position_dependent_link_cut_at_scale`) | [`dynamic_lca`](#dynamic-lca), [`dynamic_tree_vertex_add_path_sum`](#dynamic-tree-vertex-add-path-sum), [`heavy_snowfall`](#heavy-snowfall), [`tree_path_affine_sum`](#tree-path-affine-sum), [`dynamic_tree_vertex_set_path_composite`](#dynamic-tree-vertex-set-path-composite), [`incremental_minimum_spanning_forest`](#incremental-minimum-spanning-forest) |
| [`trees/lowest_common_ancestor.hpp`](../include/trees/lowest_common_ancestor.hpp) · [Guide](reference/trees/lowest_common_ancestor.md) | [contest_algorithms.cpp](../tests/contest_algorithms.cpp) (`test_graphs`) | [`lca`](#lca), [`jump_on_tree`](#jump-on-tree), [`cses_company_queries_i`](#cses-company-queries-i), [`cses_company_queries_ii`](#cses-company-queries-ii), [`cses_distance_queries`](#cses-distance-queries), [`persistent_queue`](#persistent-queue) |
| [`trees/marked_tree_queries.hpp`](../include/trees/marked_tree_queries.hpp) · [Guide](reference/trees/marked_tree_queries.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_marked_tree_queries`) | [`cses_tree_coin_collecting_i`](#cses-tree-coin-collecting-i), [`cses_tree_coin_collecting_ii`](#cses-tree-coin-collecting-ii), [`cses_creating_offices`](#cses-creating-offices) |
| [`trees/rerooting.hpp`](../include/trees/rerooting.hpp) · [Guide](reference/trees/rerooting.md) | [core_contest_patterns.cpp](../tests/core_contest_patterns.cpp) (`test_rerooting`) | [`atcoder_dp_subtree`](#atcoder-dp-subtree), [`cses_tree_distances_ii`](#cses-tree-distances-ii), [`cses_tree_distances_i`](#cses-tree-distances-i), [`tree_path_composite_sum`](#tree-path-composite-sum) |
| [`trees/tree_distance_sums.hpp`](../include/trees/tree_distance_sums.hpp) · [Guide](reference/trees/tree_distance_sums.md) | [versions_contours_arborescences.cpp](../tests/versions_contours_arborescences.cpp) (`test_distance_sums`) | [`vertex_add_range_contour_sum_on_tree`](#vertex-add-range-contour-sum-on-tree) |
| [`trees/tree_isomorphism.hpp`](../include/trees/tree_isomorphism.hpp) · [Guide](reference/trees/tree_isomorphism.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_tree_isomorphism`)<br>[library_checker_cycle_tree.cpp](../tests/library_checker_cycle_tree.cpp) (`test_rooted_subtree_classification`) | [`cses_tree_isomorphism_i`](#cses-tree-isomorphism-i), [`cses_tree_isomorphism_ii`](#cses-tree-isomorphism-ii), [`rooted_tree_isomorphism_classification`](#rooted-tree-isomorphism-classification) |
| [`trees/tree_reconstruction.hpp`](../include/trees/tree_reconstruction.hpp) · [Guide](reference/trees/tree_reconstruction.md) | [cses_advanced_graph.cpp](../tests/cses_advanced_graph.cpp) (`test_tree_reconstruction`) | [`cses_prufer_code`](#cses-prufer-code), [`cses_tree_traversals`](#cses-tree-traversals) |
| [`trees/virtual_tree.hpp`](../include/trees/virtual_tree.hpp) · [Guide](reference/trees/virtual_tree.md) | [virtual_tree.cpp](../tests/virtual_tree.cpp) (`test_virtual_tree`, `test_virtual_tree_at_scale`) | [`atcoder_minimum_steiner_tree`](#atcoder-minimum-steiner-tree) |
| [`trees/weighted_tree_diameter.hpp`](../include/trees/weighted_tree_diameter.hpp) · [Guide](reference/trees/weighted_tree_diameter.md) | [library_checker_cycle_tree.cpp](../tests/library_checker_cycle_tree.cpp) (`test_weighted_tree_diameter`) | [`tree_diameter`](#tree-diameter) |

## Submissions

### abstract-art

Published judge data and local fixtures. [Abstract Art](https://open.kattis.com/problems/abstractart) · [Adapter source](../examples/judges/abstract_art.cpp)

### aho-corasick

Upstream Library Checker and local fixtures. [Aho Corasick](https://judge.yosupo.jp/problem/aho_corasick) · [Adapter source](../examples/library-checker/aho_corasick.cpp)

### aoj-circle-intersection

Published judge data and local fixtures. [Cross Points of Circles](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_E) · [Adapter source](../examples/judges/aoj_circle_intersection.cpp)

### aoj-circle-overlap-area

Published judge data and local fixtures. [Area of Intersection between Two Circles](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_I) · [Adapter source](../examples/judges/aoj_circle_overlap_area.cpp)

### aoj-circle-polygon-area

Published judge data and local fixtures. [Intersection of a Circle and a Polygon](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_H) · [Adapter source](../examples/judges/aoj_circle_polygon_area.cpp)

### aoj-circumcircle

Published judge data and local fixtures. [Circumscribed Circle of a Triangle](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_C) · [Adapter source](../examples/judges/aoj_circumcircle.cpp)

### aoj-closest-points

Semantic oracle and local fixtures. [Closest Pair Distance (CGL_5_A)](https://onlinejudge.u-aizu.ac.jp/problems/CGL_5_A) · [Adapter source](../examples/judges/aoj_closest_points.cpp)

### aoj-common-circle-tangents

Published judge data and local fixtures. [Common Tangent](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_G) · [Adapter source](../examples/judges/aoj_common_circle_tangents.cpp)

### aoj-convex-polygon-clipping

Published judge data and local fixtures. [Convex Cut](https://onlinejudge.u-aizu.ac.jp/problems/CGL_4_C) · [Adapter source](../examples/judges/aoj_convex_polygon_clipping.cpp)

### aoj-convex-polygon-queries

Semantic oracle, published judge data, and local fixtures. [Polygon-Point Containment (CGL_3_C)](https://onlinejudge.u-aizu.ac.jp/problems/CGL_3_C) · [Adapter source](../examples/judges/aoj_convex_polygon_queries.cpp)

### aoj-line-circle-intersection

Semantic oracle, published judge data, and local fixtures. [Cross Points of a Circle and a Line](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_D) · [Adapter source](../examples/judges/aoj_line_circle_intersection.cpp)

### aoj-line-hull-intersection

Published judge data and local fixtures. [Convex Polygon Cut](https://onlinejudge.u-aizu.ac.jp/problems/CGL_4_C) · [Adapter source](../examples/judges/aoj_line_hull_intersection.cpp)

### aoj-most-distant-point

Published judge data and local fixtures. [The Most Distant Point from the Sea](https://onlinejudge.u-aizu.ac.jp/problems/1283) · [Adapter source](../examples/judges/aoj_most_distant_point.cpp)

### aoj-point-circle-tangents

Published judge data and local fixtures. [Tangent to a Circle](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_F) · [Adapter source](../examples/judges/aoj_point_circle_tangents.cpp)

### aoj-segment-distance

Semantic oracle, published judge data, and local fixtures. [Distance between Segments](https://onlinejudge.u-aizu.ac.jp/problems/CGL_2_D) · [Adapter source](../examples/judges/aoj_segment_distance.cpp)

### aoj-spherical-distance

Published judge data and local fixtures. [Surface Distance](https://onlinejudge.u-aizu.ac.jp/problems/0177) · [Adapter source](../examples/judges/aoj_spherical_distance.cpp)

### aoj-triangle-incircle

Published judge data and local fixtures. [Incircle of a Triangle](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_B) · [Adapter source](../examples/judges/aoj_triangle_incircle.cpp)

### area-of-union-of-rectangles

Upstream Library Checker and local fixtures. [Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) · [Adapter source](../examples/library-checker/area_of_union_of_rectangles.cpp)

### assignment

Upstream Library Checker and local fixtures. [Assignment Problem](https://judge.yosupo.jp/problem/assignment) · [Adapter source](../examples/library-checker/assignment.cpp)

### atcoder-crystal-switches

Semantic oracle and local fixtures. [Crystal Switches](https://atcoder.jp/contests/abc277/tasks/abc277_e) · [Adapter source](../examples/judges/atcoder_crystal_switches.cpp)

### atcoder-decayed-bridges

Semantic oracle and local fixtures. [AtCoder Decayed Bridges](https://atcoder.jp/contests/abc120/tasks/abc120_d?lang=en) · [Adapter source](../examples/judges/atcoder_decayed_bridges.cpp)

### atcoder-dp-flowers

Semantic oracle and local fixtures. [Flowers](https://atcoder.jp/contests/dp/tasks/dp_q) · [Adapter source](../examples/judges/atcoder_dp_flowers.cpp)

### atcoder-dp-subtree

Semantic oracle and local fixtures. [Subtree](https://atcoder.jp/contests/dp/tasks/dp_v?lang=en) · [Adapter source](../examples/judges/atcoder_dp_subtree.cpp)

### atcoder-minimum-steiner-tree

Semantic oracle and local fixtures. [Minimum Steiner Tree](https://atcoder.jp/contests/abc368/tasks/abc368_d?lang=en) · [Adapter source](../examples/judges/atcoder_minimum_steiner_tree.cpp)

### atcoder-peddler

Semantic oracle and local fixtures. [AtCoder Peddler](https://atcoder.jp/contests/abc188/tasks/abc188_e?lang=en) · [Adapter source](../examples/judges/atcoder_peddler.cpp)

### atcoder-segment-tree

Semantic oracle and local fixtures. [AtCoder Segment Tree](https://atcoder.jp/contests/practice2/tasks/practice2_j) · [Adapter source](../examples/judges/atcoder_segment_tree.cpp)

### atcoder-wizard-in-maze

Semantic oracle and local fixtures. [Wizard in Maze](https://atcoder.jp/contests/abc176/tasks/abc176_d?lang=en) · [Adapter source](../examples/judges/atcoder_wizard_in_maze.cpp)

### bell-number

Upstream Library Checker and local fixtures. [Bell Number](https://judge.yosupo.jp/problem/bell_number) · [Adapter source](../examples/library-checker/bell_number.cpp)

### bernoulli-number

Upstream Library Checker and local fixtures. [Bernoulli Number](https://judge.yosupo.jp/problem/bernoulli_number) · [Adapter source](../examples/library-checker/bernoulli_number.cpp)

### biconnected-components

Upstream Library Checker and local fixtures. [Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) · [Adapter source](../examples/library-checker/biconnected_components.cpp)

### binomial-coefficient-prime-mod

Upstream Library Checker and local fixtures. [Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) · [Adapter source](../examples/library-checker/binomial_coefficient_prime_mod.cpp)

### bipartite-independent-set

Upstream Library Checker and local fixtures. [Maximum Independent Set in a Bipartite Graph](https://judge.yosupo.jp/problem/bipartite_independent_set) · [Adapter source](../examples/library-checker/bipartite_independent_set.cpp)

### bipartitematching

Upstream Library Checker and local fixtures. [Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching) · [Adapter source](../examples/library-checker/bipartitematching.cpp)

### bitwise-and-convolution

Upstream Library Checker and local fixtures. [Bitwise AND Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) · [Adapter source](../examples/library-checker/bitwise_and_convolution.cpp)

### bitwise-xor-convolution

Upstream Library Checker and local fixtures. [Bitwise XOR Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) · [Adapter source](../examples/library-checker/bitwise_xor_convolution.cpp)

### cartesian-tree

Upstream Library Checker and local fixtures. [Cartesian Tree](https://judge.yosupo.jp/problem/cartesian_tree) · [Adapter source](../examples/library-checker/cartesian_tree.cpp)

### cheese-if-you-please

Published judge data and local fixtures. [Cheese, If You Please](https://qoj.ac/problem/2457) · [Adapter source](../examples/judges/cheese_if_you_please.cpp)

### closest-pair

Upstream Library Checker and local fixtures. [Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair) · [Adapter source](../examples/library-checker/closest_pair.cpp)

### codeforces-mogohu-rea

Published judge data and local fixtures. [Mogohu-Rea Idol](https://codeforces.com/problemset/problem/87/E) · [Adapter source](../examples/judges/codeforces_mogohu_rea.cpp)

### codeforces-polygon-balance

Published judge data and local fixtures. [Hag's Khashba](https://codeforces.com/problemset/problem/975/E) · [Adapter source](../examples/judges/codeforces_polygon_balance.cpp)

### codeforces-prefixes-and-suffixes

Semantic oracle and local fixtures. [Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D) · [Adapter source](../examples/judges/codeforces_prefixes_and_suffixes.cpp)

### codeforces-sereja-and-brackets

Semantic oracle and local fixtures. [Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) · [Adapter source](../examples/judges/codeforces_sereja_and_brackets.cpp)

### combinations

Semantic oracle and local fixtures. [UVa 369 Combinations](https://onlinejudge.org/external/3/369.pdf) · [Adapter source](../examples/judges/combinations.cpp)

### composition-of-formal-power-series

Upstream Library Checker and local fixtures. [Composition of Formal Power Series](https://judge.yosupo.jp/problem/composition_of_formal_power_series) · [Adapter source](../examples/library-checker/composition_of_formal_power_series_large.cpp)

### composition-of-formal-power-series-large

Upstream Library Checker and local fixtures. [Composition of Formal Power Series (Large)](https://judge.yosupo.jp/problem/composition_of_formal_power_series_large) · [Adapter source](../examples/library-checker/composition_of_formal_power_series_large.cpp)

### compositional-inverse-of-formal-power-series

Upstream Library Checker and local fixtures. [Compositional Inverse of Formal Power Series](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series) · [Adapter source](../examples/library-checker/compositional_inverse_of_formal_power_series_large.cpp)

### compositional-inverse-of-formal-power-series-large

Upstream Library Checker and local fixtures. [Compositional Inverse of Formal Power Series (Large)](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large) · [Adapter source](../examples/library-checker/compositional_inverse_of_formal_power_series_large.cpp)

### connected-components-of-complement-graph

Upstream Library Checker and local fixtures. [Connected Components of Complement Graph](https://judge.yosupo.jp/problem/connected_components_of_complement_graph) · [Adapter source](../examples/library-checker/connected_components_of_complement_graph.cpp)

### conversion-from-monomial-basis-to-newton-basis

Upstream Library Checker and local fixtures. [Conversion from Monomial Basis to Newton Basis](https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis) · [Adapter source](../examples/library-checker/conversion_from_monomial_basis_to_newton_basis.cpp)

### convolution-mod

Upstream Library Checker and local fixtures. [Convolution mod 998244353](https://judge.yosupo.jp/problem/convolution_mod) · [Adapter source](../examples/library-checker/convolution_mod.cpp) · [Booklet adapter](../print/adapters/convolution_mod.cpp)

### convolution-mod-1000000007

Upstream Library Checker and local fixtures. [Convolution mod 1,000,000,007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) · [Adapter source](../examples/library-checker/convolution_mod_1000000007.cpp)

### counting-eulerian-circuits

Upstream Library Checker and local fixtures. [Counting Eulerian Circuits](https://judge.yosupo.jp/problem/counting_eulerian_circuits) · [Adapter source](../examples/library-checker/counting_eulerian_circuits.cpp)

### counting-spanning-tree-directed

Upstream Library Checker and local fixtures. [Counting Spanning Trees (Directed)](https://judge.yosupo.jp/problem/counting_spanning_tree_directed) · [Adapter source](../examples/library-checker/counting_spanning_tree_directed.cpp)

### counting-spanning-tree-undirected

Upstream Library Checker and local fixtures. [Counting Spanning Trees (Undirected)](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) · [Adapter source](../examples/library-checker/counting_spanning_tree_undirected.cpp)

### course-schedule

Semantic oracle and local fixtures. [CSES Course Schedule](https://cses.fi/problemset/task/1679/) · [Adapter source](../examples/judges/course_schedule.cpp)

### cses-acyclic-graph-edges

Semantic oracle and local fixtures. [Acyclic Graph Edges](https://cses.fi/problemset/task/1756/) · [Adapter source](../examples/judges/cses_acyclic_graph_edges.cpp)

### cses-advertisement

Semantic oracle and local fixtures. [Advertisement](https://cses.fi/problemset/task/1142/) · [Adapter source](../examples/judges/cses_advertisement.cpp)

### cses-all-letter-subgrid-count-i

Semantic oracle and local fixtures. [All Letter Subgrid Count I](https://cses.fi/problemset/task/3415/) · [Adapter source](../examples/judges/cses_all_letter_subgrid_count_i.cpp)

### cses-all-letter-subgrid-count-ii

Semantic oracle and local fixtures. [All Letter Subgrid Count II](https://cses.fi/problemset/task/3416/) · [Adapter source](../examples/judges/cses_all_letter_subgrid_count_ii.cpp)

### cses-all-manhattan-distances

Semantic oracle and local fixtures. [All Manhattan Distances](https://cses.fi/problemset/task/3411/) · [Adapter source](../examples/judges/cses_all_manhattan_distances.cpp)

### cses-all-palindromes

Semantic oracle and local fixtures. [All Palindromes](https://cses.fi/problemset/task/3138/) · [Adapter source](../examples/judges/cses_all_palindromes.cpp)

### cses-all-subarray-xors

Semantic oracle and local fixtures. [All Subarray Xors](https://cses.fi/problemset/task/3233/) · [Adapter source](../examples/judges/cses_all_subarray_xors.cpp)

### cses-and-subset-count

Semantic oracle and local fixtures. [And Subset Count](https://cses.fi/problemset/task/3141/) · [Adapter source](../examples/judges/cses_and_subset_count.cpp)

### cses-another-game

Semantic oracle and local fixtures. [Another Game](https://cses.fi/problemset/task/2208/) · [Adapter source](../examples/judges/cses_another_game.cpp)

### cses-apartments

Semantic oracle and local fixtures. [Apartments](https://cses.fi/problemset/task/1084/) · [Adapter source](../examples/judges/cses_apartments.cpp)

### cses-apple-division

Semantic oracle and local fixtures. [Apple Division](https://cses.fi/problemset/task/1623/) · [Adapter source](../examples/judges/cses_apple_division.cpp)

### cses-apples-and-bananas

Semantic oracle and local fixtures. [Apples and Bananas](https://cses.fi/problemset/task/2111/) · [Adapter source](../examples/judges/cses_apples_and_bananas.cpp)

### cses-area-of-rectangles

Semantic oracle and local fixtures. [Area of Rectangles](https://cses.fi/problemset/task/1741/) · [Adapter source](../examples/judges/cses_area_of_rectangles.cpp)

### cses-array-description

Semantic oracle and local fixtures. [Array Description](https://cses.fi/problemset/task/1746/) · [Adapter source](../examples/judges/cses_array_description.cpp)

### cses-array-division

Semantic oracle and local fixtures. [Array Division](https://cses.fi/problemset/task/1085/) · [Adapter source](../examples/judges/cses_array_division.cpp)

### cses-beautiful-permutation-ii

Semantic oracle and local fixtures. [Beautiful Permutation II](https://cses.fi/problemset/task/3175/) · [Adapter source](../examples/judges/cses_beautiful_permutation_ii.cpp)

### cses-binary-subsequences

Semantic oracle and local fixtures. [Binary Subsequences](https://cses.fi/problemset/task/2430/) · [Adapter source](../examples/judges/cses_binary_subsequences.cpp)

### cses-binomial-coefficients

Semantic oracle and local fixtures. [Binomial Coefficients](https://cses.fi/problemset/task/1079/) · [Adapter source](../examples/judges/cses_binomial_coefficients.cpp)

### cses-bit-inversions

Semantic oracle and local fixtures. [Bit Inversions](https://cses.fi/problemset/task/1188/) · [Adapter source](../examples/judges/cses_bit_inversions.cpp)

### cses-bit-strings

Semantic oracle and local fixtures. [Bit Strings](https://cses.fi/problemset/task/1617/) · [Adapter source](../examples/judges/cses_bit_strings.cpp)

### cses-bit-substrings

Semantic oracle and local fixtures. [Bit Substrings](https://cses.fi/problemset/task/2115/) · [Adapter source](../examples/judges/cses_bit_substrings.cpp)

### cses-book-shop

Semantic oracle and local fixtures. [Book Shop](https://cses.fi/problemset/task/1158/) · [Adapter source](../examples/judges/cses_book_shop.cpp)

### cses-book-shop-ii

Semantic oracle and local fixtures. [Book Shop II](https://cses.fi/problemset/task/1159/) · [Adapter source](../examples/judges/cses_book_shop_ii.cpp)

### cses-border-subgrid-count-i

Semantic oracle and local fixtures. [Border Subgrid Count I](https://cses.fi/problemset/task/3417/) · [Adapter source](../examples/judges/cses_border_subgrid_count_i.cpp)

### cses-border-subgrid-count-ii

Semantic oracle and local fixtures. [Border Subgrid Count II](https://cses.fi/problemset/task/3418/) · [Adapter source](../examples/judges/cses_border_subgrid_count_ii.cpp)

### cses-bouncing-ball-cycle

Semantic oracle and local fixtures. [Bouncing Ball Cycle](https://cses.fi/problemset/task/3216/) · [Adapter source](../examples/judges/cses_bouncing_ball_cycle.cpp)

### cses-bouncing-ball-steps

Semantic oracle and local fixtures. [Bouncing Ball Steps](https://cses.fi/problemset/task/3215/) · [Adapter source](../examples/judges/cses_bouncing_ball_steps.cpp)

### cses-bracket-sequences-i

Semantic oracle and local fixtures. [Bracket Sequences I](https://cses.fi/problemset/task/2064/) · [Adapter source](../examples/judges/cses_bracket_sequences_i.cpp)

### cses-bracket-sequences-ii

Semantic oracle and local fixtures. [Bracket Sequences II](https://cses.fi/problemset/task/2187/) · [Adapter source](../examples/judges/cses_bracket_sequences_ii.cpp)

### cses-bubble-sort-rounds-i

Semantic oracle and local fixtures. [Bubble Sort Rounds I](https://cses.fi/problemset/task/3151/) · [Adapter source](../examples/judges/cses_bubble_sort_rounds_i.cpp)

### cses-bubble-sort-rounds-ii

Semantic oracle and local fixtures. [Bubble Sort Rounds II](https://cses.fi/problemset/task/3152/) · [Adapter source](../examples/judges/cses_bubble_sort_rounds_ii.cpp)

### cses-building-roads

Semantic oracle and local fixtures. [Building Roads](https://cses.fi/problemset/task/1666/) · [Adapter source](../examples/judges/cses_building_roads.cpp)

### cses-building-teams

Semantic oracle and local fixtures. [Building Teams](https://cses.fi/problemset/task/1668/) · [Adapter source](../examples/judges/cses_building_teams.cpp)

### cses-bus-companies

Semantic oracle and local fixtures. [Bus Companies](https://cses.fi/problemset/task/3158/) · [Adapter source](../examples/judges/cses_bus_companies.cpp)

### cses-candy-lottery

Semantic oracle and local fixtures. [Candy Lottery](https://cses.fi/problemset/task/1727/) · [Adapter source](../examples/judges/cses_candy_lottery.cpp)

### cses-chess-tournament

Semantic oracle and local fixtures. [Chess Tournament](https://cses.fi/problemset/task/1697/) · [Adapter source](../examples/judges/cses_chess_tournament.cpp)

### cses-chessboard-and-queens

Semantic oracle and local fixtures. [Chessboard and Queens](https://cses.fi/problemset/task/1624/) · [Adapter source](../examples/judges/cses_chessboard_and_queens.cpp)

### cses-christmas-party

Semantic oracle and local fixtures. [Christmas Party](https://cses.fi/problemset/task/1717/) · [Adapter source](../examples/judges/cses_christmas_party.cpp)

### cses-coding-company

Semantic oracle and local fixtures. [Coding Company](https://cses.fi/problemset/task/1665/) · [Adapter source](../examples/judges/cses_coding_company.cpp)

### cses-coin-arrangement

Semantic oracle and local fixtures. [Coin Arrangement](https://cses.fi/problemset/task/2180/) · [Adapter source](../examples/judges/cses_coin_arrangement.cpp)

### cses-coin-collector

Semantic oracle and local fixtures. [Coin Collector](https://cses.fi/problemset/task/1686/) · [Adapter source](../examples/judges/cses_coin_collector.cpp)

### cses-coin-combinations-i

Semantic oracle and local fixtures. [Coin Combinations I](https://cses.fi/problemset/task/1635/) · [Adapter source](../examples/judges/cses_coin_combinations_i.cpp)

### cses-coin-combinations-ii

Semantic oracle and local fixtures. [Coin Combinations II](https://cses.fi/problemset/task/1636/) · [Adapter source](../examples/judges/cses_coin_combinations_ii.cpp)

### cses-coin-grid

Semantic oracle and local fixtures. [Coin Grid](https://cses.fi/problemset/task/1709/) · [Adapter source](../examples/judges/cses_coin_grid.cpp)

### cses-coin-piles

Semantic oracle and local fixtures. [Coin Piles](https://cses.fi/problemset/task/1754/) · [Adapter source](../examples/judges/cses_coin_piles.cpp)

### cses-collecting-numbers

Semantic oracle and local fixtures. [Collecting Numbers](https://cses.fi/problemset/task/2216/) · [Adapter source](../examples/judges/cses_collecting_numbers.cpp)

### cses-collecting-numbers-distribution

Semantic oracle and local fixtures. [Collecting Numbers Distribution](https://cses.fi/problemset/task/3157/) · [Adapter source](../examples/judges/cses_collecting_numbers_distribution.cpp)

### cses-collecting-numbers-ii

Semantic oracle and local fixtures. [Collecting Numbers II](https://cses.fi/problemset/task/2217/) · [Adapter source](../examples/judges/cses_collecting_numbers_ii.cpp)

### cses-colored-chairs

Interactive judge, semantic oracle, and local fixtures. [Colored Chairs](https://cses.fi/problemset/task/3273/) · [Adapter source](../examples/judges/cses_colored_chairs.cpp)

### cses-common-divisors

Semantic oracle and local fixtures. [Common Divisors](https://cses.fi/problemset/task/1081/) · [Adapter source](../examples/judges/cses_common_divisors.cpp)

### cses-company-queries-i

Semantic oracle and local fixtures. [Company Queries I](https://cses.fi/problemset/task/1687/) · [Adapter source](../examples/judges/cses_company_queries_i.cpp)

### cses-company-queries-ii

Semantic oracle and local fixtures. [Company Queries II](https://cses.fi/problemset/task/1688/) · [Adapter source](../examples/judges/cses_company_queries_ii.cpp)

### cses-concert-tickets

Semantic oracle and local fixtures. [Concert Tickets](https://cses.fi/problemset/task/1091/) · [Adapter source](../examples/judges/cses_concert_tickets.cpp)

### cses-convex-hull

Semantic oracle and local fixtures. [Convex Hull](https://cses.fi/problemset/task/2195/) · [Adapter source](../examples/judges/cses_convex_hull.cpp)

### cses-corner-subgrid-check

Semantic oracle and local fixtures. [Corner Subgrid Check](https://cses.fi/problemset/task/3360/) · [Adapter source](../examples/judges/cses_corner_subgrid_check.cpp)

### cses-corner-subgrid-count

Semantic oracle and local fixtures. [Corner Subgrid Count](https://cses.fi/problemset/task/2137/) · [Adapter source](../examples/judges/cses_corner_subgrid_count.cpp)

### cses-counting-bishops

Semantic oracle and local fixtures. [Counting Bishops](https://cses.fi/problemset/task/2176/) · [Adapter source](../examples/judges/cses_counting_bishops.cpp)

### cses-counting-bits

Semantic oracle and local fixtures. [Counting Bits](https://cses.fi/problemset/task/1146/) · [Adapter source](../examples/judges/cses_counting_bits.cpp)

### cses-counting-coprime-pairs

Semantic oracle and local fixtures. [Counting Coprime Pairs](https://cses.fi/problemset/task/2417/) · [Adapter source](../examples/judges/cses_counting_coprime_pairs.cpp)

### cses-counting-divisors

Semantic oracle and local fixtures. [Counting Divisors](https://cses.fi/problemset/task/1713/) · [Adapter source](../examples/judges/cses_counting_divisors.cpp)

### cses-counting-grids

Semantic oracle and local fixtures. [Counting Grids](https://cses.fi/problemset/task/2210/) · [Adapter source](../examples/judges/cses_counting_grids.cpp)

### cses-counting-lcm-arrays

Semantic oracle and local fixtures. [Counting LCM Arrays](https://cses.fi/problemset/task/3169/) · [Adapter source](../examples/judges/cses_counting_lcm_arrays.cpp)

### cses-counting-necklaces

Semantic oracle and local fixtures. [Counting Necklaces](https://cses.fi/problemset/task/2209/) · [Adapter source](../examples/judges/cses_counting_necklaces.cpp)

### cses-counting-numbers

Semantic oracle and local fixtures. [Counting Numbers](https://cses.fi/problemset/task/2220/) · [Adapter source](../examples/judges/cses_counting_numbers.cpp)

### cses-counting-paths

Semantic oracle and local fixtures. [Counting Paths](https://cses.fi/problemset/task/1136/) · [Adapter source](../examples/judges/cses_counting_paths.cpp)

### cses-counting-patterns

Semantic oracle and local fixtures. [CSES Counting Patterns](https://cses.fi/problemset/task/2103/) · [Adapter source](../examples/judges/cses_counting_patterns.cpp)

### cses-counting-permutations

Semantic oracle and local fixtures. [Counting Permutations](https://cses.fi/problemset/task/1075/) · [Adapter source](../examples/judges/cses_counting_permutations.cpp)

### cses-counting-reorders

Semantic oracle and local fixtures. [Counting Reorders](https://cses.fi/problemset/task/2421/) · [Adapter source](../examples/judges/cses_counting_reorders.cpp)

### cses-counting-rooms

Semantic oracle and local fixtures. [Counting Rooms](https://cses.fi/problemset/task/1192/) · [Adapter source](../examples/judges/cses_counting_rooms.cpp)

### cses-counting-sequences

Semantic oracle and local fixtures. [Counting Sequences](https://cses.fi/problemset/task/2228/) · [Adapter source](../examples/judges/cses_counting_sequences.cpp)

### cses-counting-tilings

Semantic oracle and local fixtures. [Counting Tilings](https://cses.fi/problemset/task/2181/) · [Adapter source](../examples/judges/cses_counting_tilings.cpp)

### cses-counting-towers

Semantic oracle and local fixtures. [Counting Towers](https://cses.fi/problemset/task/2413/) · [Adapter source](../examples/judges/cses_counting_towers.cpp)

### cses-course-schedule-ii

Semantic oracle and local fixtures. [Course Schedule II](https://cses.fi/problemset/task/1757/) · [Adapter source](../examples/judges/cses_course_schedule_ii.cpp)

### cses-creating-offices

Semantic oracle and local fixtures. [Creating Offices](https://cses.fi/problemset/task/1752/) · [Adapter source](../examples/judges/cses_creating_offices.cpp)

### cses-creating-strings

Semantic oracle and local fixtures. [Creating Strings](https://cses.fi/problemset/task/1622/) · [Adapter source](../examples/judges/cses_creating_strings.cpp)

### cses-creating-strings-ii

Semantic oracle and local fixtures. [Creating Strings II](https://cses.fi/problemset/task/1715/) · [Adapter source](../examples/judges/cses_creating_strings_ii.cpp)

### cses-critical-cities

Semantic oracle and local fixtures. [Critical Cities](https://cses.fi/problemset/task/1703/) · [Adapter source](../examples/judges/cses_critical_cities.cpp)

### cses-cycle-finding

Semantic oracle and local fixtures. [Cycle Finding](https://cses.fi/problemset/task/1197/) · [Adapter source](../examples/judges/cses_cycle_finding.cpp)

### cses-cyclic-array

Semantic oracle and local fixtures. [Cyclic Array](https://cses.fi/problemset/task/1191/) · [Adapter source](../examples/judges/cses_cyclic_array.cpp)

### cses-de-bruijn-sequence

Semantic oracle and local fixtures. [De Bruijn Sequence](https://cses.fi/problemset/task/1692/) · [Adapter source](../examples/judges/cses_de_bruijn_sequence.cpp)

### cses-dice-combinations

Semantic oracle and local fixtures. [Dice Combinations](https://cses.fi/problemset/task/1633/) · [Adapter source](../examples/judges/cses_dice_combinations.cpp)

### cses-dice-probability

Semantic oracle and local fixtures. [Dice Probability](https://cses.fi/problemset/task/1725/) · [Adapter source](../examples/judges/cses_dice_probability.cpp)

### cses-digit-queries

Semantic oracle and local fixtures. [Digit Queries](https://cses.fi/problemset/task/2431/) · [Adapter source](../examples/judges/cses_digit_queries.cpp)

### cses-distance-queries

Semantic oracle and local fixtures. [Distance Queries](https://cses.fi/problemset/task/1135/) · [Adapter source](../examples/judges/cses_distance_queries.cpp)

### cses-distinct-colors

Semantic oracle and local fixtures. [Distinct Colors](https://cses.fi/problemset/task/1139/) · [Adapter source](../examples/judges/cses_distinct_colors.cpp)

### cses-distinct-numbers

Semantic oracle and local fixtures. [Distinct Numbers](https://cses.fi/problemset/task/1621/) · [Adapter source](../examples/judges/cses_distinct_numbers.cpp)

### cses-distinct-routes-ii

Semantic oracle and local fixtures. [Distinct Routes II](https://cses.fi/problemset/task/2130/) · [Adapter source](../examples/judges/cses_distinct_routes_ii.cpp)

### cses-distinct-subsequences

Semantic oracle and local fixtures. [Distinct Subsequences](https://cses.fi/problemset/task/1149/) · [Adapter source](../examples/judges/cses_distinct_subsequences.cpp)

### cses-distinct-substrings

Semantic oracle and local fixtures. [Distinct Substrings](https://cses.fi/problemset/task/2105/) · [Adapter source](../examples/judges/cses_distinct_substrings.cpp)

### cses-distinct-sums-grid

Semantic oracle and local fixtures. [Distinct Sums Grid](https://cses.fi/problemset/task/3424/) · [Adapter source](../examples/judges/cses_distinct_sums_grid.cpp)

### cses-distinct-values-queries

Semantic oracle and local fixtures. [Distinct Values Queries](https://cses.fi/problemset/task/1734/) · [Adapter source](../examples/judges/cses_distinct_values_queries.cpp)

### cses-distinct-values-queries-ii

Semantic oracle and local fixtures. [Distinct Values Queries II](https://cses.fi/problemset/task/3356/) · [Adapter source](../examples/judges/cses_distinct_values_queries_ii.cpp)

### cses-distinct-values-splits

Semantic oracle and local fixtures. [Distinct Values Splits](https://cses.fi/problemset/task/3190/) · [Adapter source](../examples/judges/cses_distinct_values_splits.cpp)

### cses-distinct-values-subarrays

Semantic oracle and local fixtures. [Distinct Values Subarrays](https://cses.fi/problemset/task/3420/) · [Adapter source](../examples/judges/cses_distinct_values_subarrays.cpp)

### cses-distinct-values-subarrays-ii

Semantic oracle and local fixtures. [Distinct Values Subarrays II](https://cses.fi/problemset/task/2428/) · [Adapter source](../examples/judges/cses_distinct_values_subarrays_ii.cpp)

### cses-distinct-values-subsequences

Semantic oracle and local fixtures. [Distinct Values Subsequences](https://cses.fi/problemset/task/3421/) · [Adapter source](../examples/judges/cses_distinct_values_subsequences.cpp)

### cses-distinct-values-sum

Semantic oracle and local fixtures. [Distinct Values Sum](https://cses.fi/problemset/task/3150/) · [Adapter source](../examples/judges/cses_distinct_values_sum.cpp)

### cses-distributing-apples

Semantic oracle and local fixtures. [Distributing Apples](https://cses.fi/problemset/task/1716/) · [Adapter source](../examples/judges/cses_distributing_apples.cpp)

### cses-divisor-analysis

Semantic oracle and local fixtures. [Divisor Analysis](https://cses.fi/problemset/task/2182/) · [Adapter source](../examples/judges/cses_divisor_analysis.cpp)

### cses-dynamic-connectivity

Semantic oracle and local fixtures. [CSES Dynamic Connectivity](https://cses.fi/problemset/task/2133/) · [Adapter source](../examples/judges/cses_dynamic_connectivity.cpp)

### cses-dynamic-range-minimum

Semantic oracle and local fixtures. [Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649/) · [Adapter source](../examples/judges/cses_dynamic_range_minimum.cpp)

### cses-dynamic-range-sum

Semantic oracle and local fixtures. [Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648/) · [Adapter source](../examples/judges/cses_dynamic_range_sum.cpp)

### cses-edit-distance

Semantic oracle and local fixtures. [Edit Distance](https://cses.fi/problemset/task/1639/) · [Adapter source](../examples/judges/cses_edit_distance.cpp)

### cses-elevator-rides

Semantic oracle and local fixtures. [Elevator Rides](https://cses.fi/problemset/task/1653/) · [Adapter source](../examples/judges/cses_elevator_rides.cpp)

### cses-empty-string

Semantic oracle and local fixtures. [Empty String](https://cses.fi/problemset/task/1080/) · [Adapter source](../examples/judges/cses_empty_string.cpp)

### cses-eulerian-subgraphs

Semantic oracle and local fixtures. [Eulerian Subgraphs](https://cses.fi/problemset/task/2078/) · [Adapter source](../examples/judges/cses_eulerian_subgraphs.cpp)

### cses-even-outdegree-edges

Semantic oracle and local fixtures. [Even Outdegree Edges](https://cses.fi/problemset/task/2179/) · [Adapter source](../examples/judges/cses_even_outdegree_edges.cpp)

### cses-exponentiation

Semantic oracle and local fixtures. [Exponentiation](https://cses.fi/problemset/task/1095/) · [Adapter source](../examples/judges/cses_exponentiation.cpp)

### cses-exponentiation-ii

Semantic oracle and local fixtures. [Exponentiation II](https://cses.fi/problemset/task/1712/) · [Adapter source](../examples/judges/cses_exponentiation_ii.cpp)

### cses-factory-machines

Semantic oracle and local fixtures. [Factory Machines](https://cses.fi/problemset/task/1620/) · [Adapter source](../examples/judges/cses_factory_machines.cpp)

### cses-ferris-wheel

Semantic oracle and local fixtures. [Ferris Wheel](https://cses.fi/problemset/task/1090/) · [Adapter source](../examples/judges/cses_ferris_wheel.cpp)

### cses-fibonacci-numbers

Semantic oracle and local fixtures. [Fibonacci Numbers](https://cses.fi/problemset/task/1722/) · [Adapter source](../examples/judges/cses_fibonacci_numbers.cpp)

### cses-filled-subgrid-count-i

Semantic oracle and local fixtures. [Filled Subgrid Count I](https://cses.fi/problemset/task/3413/) · [Adapter source](../examples/judges/cses_filled_subgrid_count_i.cpp)

### cses-filled-subgrid-count-ii

Semantic oracle and local fixtures. [Filled Subgrid Count II](https://cses.fi/problemset/task/3414/) · [Adapter source](../examples/judges/cses_filled_subgrid_count_ii.cpp)

### cses-filling-trominos

Semantic oracle and local fixtures. [Filling Trominos](https://cses.fi/problemset/task/2423/) · [Adapter source](../examples/judges/cses_filling_trominos.cpp)

### cses-finding-a-centroid

Semantic oracle and local fixtures. [Finding a Centroid](https://cses.fi/problemset/task/2079/) · [Adapter source](../examples/judges/cses_finding_a_centroid.cpp)

### cses-finding-borders

Semantic oracle and local fixtures. [Finding Borders](https://cses.fi/problemset/task/1732/) · [Adapter source](../examples/judges/cses_finding_borders.cpp)

### cses-finding-patterns

Semantic oracle and local fixtures. [Finding Patterns](https://cses.fi/problemset/task/2102/) · [Adapter source](../examples/judges/cses_finding_patterns.cpp)

### cses-finding-periods

Semantic oracle and local fixtures. [Finding Periods](https://cses.fi/problemset/task/1733/) · [Adapter source](../examples/judges/cses_finding_periods.cpp)

### cses-fixed-length-paths-ii

Semantic oracle and local fixtures. [Fixed-Length Paths II](https://cses.fi/problemset/task/2081/) · [Adapter source](../examples/judges/cses_fixed_length_paths_ii.cpp)

### cses-fixed-length-walk-queries

Semantic oracle and local fixtures. [Fixed Length Walk Queries](https://cses.fi/problemset/task/3357/) · [Adapter source](../examples/judges/cses_fixed_length_walk_queries.cpp)

### cses-flight-discount

Semantic oracle and local fixtures. [Flight Discount](https://cses.fi/problemset/task/1195/) · [Adapter source](../examples/judges/cses_flight_discount.cpp)

### cses-flight-route-requests

Semantic oracle and local fixtures. [Flight Route Requests](https://cses.fi/problemset/task/1699/) · [Adapter source](../examples/judges/cses_flight_route_requests.cpp)

### cses-flight-routes

Semantic oracle and local fixtures. [Flight Routes](https://cses.fi/problemset/task/1196/) · [Adapter source](../examples/judges/cses_flight_routes.cpp)

### cses-flight-routes-check

Semantic oracle and local fixtures. [Flight Routes Check](https://cses.fi/problemset/task/1682/) · [Adapter source](../examples/judges/cses_flight_routes_check.cpp)

### cses-food-division

Semantic oracle and local fixtures. [Food Division](https://cses.fi/problemset/task/1189/) · [Adapter source](../examples/judges/cses_food_division.cpp)

### cses-forbidden-cities

Semantic oracle and local fixtures. [Forbidden Cities](https://cses.fi/problemset/task/1705/) · [Adapter source](../examples/judges/cses_forbidden_cities.cpp)

### cses-forest-queries

Semantic oracle and local fixtures. [Forest Queries](https://cses.fi/problemset/task/1652/) · [Adapter source](../examples/judges/cses_forest_queries.cpp)

### cses-forest-queries-ii

Semantic oracle and local fixtures. [Forest Queries II](https://cses.fi/problemset/task/1739/) · [Adapter source](../examples/judges/cses_forest_queries_ii.cpp)

### cses-functional-graph-distribution

Semantic oracle and local fixtures. [Functional Graph Distribution](https://cses.fi/problemset/task/2415/) · [Adapter source](../examples/judges/cses_functional_graph_distribution.cpp)

### cses-game-routes

Semantic oracle and local fixtures. [Game Routes](https://cses.fi/problemset/task/1681/) · [Adapter source](../examples/judges/cses_game_routes.cpp)

### cses-gcd-subsets

Semantic oracle and local fixtures. [GCD Subsets](https://cses.fi/problemset/task/3161/) · [Adapter source](../examples/judges/cses_gcd_subsets.cpp)

### cses-giant-pizza

Semantic oracle and local fixtures. [Giant Pizza](https://cses.fi/problemset/task/1684/) · [Adapter source](../examples/judges/cses_giant_pizza.cpp)

### cses-graph-coloring

Semantic oracle and local fixtures. [Graph Coloring](https://cses.fi/problemset/task/3308/) · [Adapter source](../examples/judges/cses_graph_coloring.cpp)

### cses-graph-girth

Semantic oracle and local fixtures. [Graph Girth](https://cses.fi/problemset/task/1707/) · [Adapter source](../examples/judges/cses_graph_girth.cpp)

### cses-graph-paths-i

Semantic oracle and local fixtures. [Graph Paths I](https://cses.fi/problemset/task/1723/) · [Adapter source](../examples/judges/cses_graph_paths_i.cpp)

### cses-graph-paths-ii

Semantic oracle and local fixtures. [Graph Paths II](https://cses.fi/problemset/task/1724/) · [Adapter source](../examples/judges/cses_graph_paths_ii.cpp)

### cses-gray-code

Semantic oracle and local fixtures. [Gray Code](https://cses.fi/problemset/task/2205/) · [Adapter source](../examples/judges/cses_gray_code.cpp)

### cses-grid-coloring-i

Semantic oracle and local fixtures. [Grid Coloring I](https://cses.fi/problemset/task/3311/) · [Adapter source](../examples/judges/cses_grid_coloring_i.cpp)

### cses-grid-coloring-ii

Semantic oracle and local fixtures. [Grid Coloring II](https://cses.fi/problemset/task/3312/) · [Adapter source](../examples/judges/cses_grid_coloring_ii.cpp)

### cses-grid-completion

Semantic oracle and local fixtures. [Grid Completion](https://cses.fi/problemset/task/2429/) · [Adapter source](../examples/judges/cses_grid_completion.cpp)

### cses-grid-path-construction

Semantic oracle and local fixtures. [Grid Path Construction](https://cses.fi/problemset/task/2418/) · [Adapter source](../examples/judges/cses_grid_path_construction.cpp)

### cses-grid-path-description

Semantic oracle and local fixtures. [Grid Path Description](https://cses.fi/problemset/task/1625/) · [Adapter source](../examples/judges/cses_grid_path_description.cpp)

### cses-grid-paths-i

Semantic oracle and local fixtures. [Grid Paths I](https://cses.fi/problemset/task/1638/) · [Adapter source](../examples/judges/cses_grid_paths_i.cpp)

### cses-grid-paths-ii

Semantic oracle and local fixtures. [Grid Paths II](https://cses.fi/problemset/task/1078/) · [Adapter source](../examples/judges/cses_grid_paths_ii.cpp)

### cses-grid-puzzle-i

Semantic oracle and local fixtures. [Grid Puzzle I](https://cses.fi/problemset/task/2432/) · [Adapter source](../examples/judges/cses_grid_puzzle_i.cpp)

### cses-grid-puzzle-ii

Semantic oracle and local fixtures. [Grid Puzzle II](https://cses.fi/problemset/task/2131/) · [Adapter source](../examples/judges/cses_grid_puzzle_ii.cpp)

### cses-grundys-game

Semantic oracle and local fixtures. [Grundy's Game](https://cses.fi/problemset/task/2207/) · [Adapter source](../examples/judges/cses_grundys_game.cpp)

### cses-hamiltonian-flights

Semantic oracle and local fixtures. [Hamiltonian Flights](https://cses.fi/problemset/task/1690/) · [Adapter source](../examples/judges/cses_hamiltonian_flights.cpp)

### cses-hamming-distance

Semantic oracle and local fixtures. [Hamming Distance](https://cses.fi/problemset/task/2136/) · [Adapter source](../examples/judges/cses_hamming_distance.cpp)

### cses-hidden-integer

Interactive judge, semantic oracle, and local fixtures. [Hidden Integer](https://cses.fi/problemset/task/3112/) · [Adapter source](../examples/judges/cses_hidden_integer.cpp)

### cses-hidden-permutation

Interactive judge, semantic oracle, and local fixtures. [Hidden Permutation](https://cses.fi/problemset/task/3139/) · [Adapter source](../examples/judges/cses_hidden_permutation.cpp)

### cses-high-score

Semantic oracle and local fixtures. [High Score](https://cses.fi/problemset/task/1673/) · [Adapter source](../examples/judges/cses_high_score.cpp)

### cses-hotel-queries

Semantic oracle and local fixtures. [Hotel Queries](https://cses.fi/problemset/task/1143/) · [Adapter source](../examples/judges/cses_hotel_queries.cpp)

### cses-houses-and-schools

Semantic oracle and local fixtures. [Houses and Schools](https://cses.fi/problemset/task/2087/) · [Adapter source](../examples/judges/cses_houses_and_schools.cpp)

### cses-increasing-array

Semantic oracle and local fixtures. [Increasing Array](https://cses.fi/problemset/task/1094/) · [Adapter source](../examples/judges/cses_increasing_array.cpp)

### cses-increasing-array-ii

Semantic oracle and local fixtures. [Increasing Array II](https://cses.fi/problemset/task/2132/) · [Adapter source](../examples/judges/cses_increasing_array_ii.cpp)

### cses-increasing-array-queries

Semantic oracle and local fixtures. [Increasing Array Queries](https://cses.fi/problemset/task/2416/) · [Adapter source](../examples/judges/cses_increasing_array_queries.cpp)

### cses-increasing-subsequence

Semantic oracle and local fixtures. [Increasing Subsequence](https://cses.fi/problemset/task/1145/) · [Adapter source](../examples/judges/cses_increasing_subsequence.cpp)

### cses-increasing-subsequence-ii

Semantic oracle and local fixtures. [Increasing Subsequence II](https://cses.fi/problemset/task/1748/) · [Adapter source](../examples/judges/cses_increasing_subsequence_ii.cpp)

### cses-inverse-inversions

Semantic oracle and local fixtures. [Inverse Inversions](https://cses.fi/problemset/task/2214/) · [Adapter source](../examples/judges/cses_inverse_inversions.cpp)

### cses-inverse-suffix-array

Semantic oracle and local fixtures. [Inverse Suffix Array](https://cses.fi/problemset/task/3225/) · [Adapter source](../examples/judges/cses_inverse_suffix_array.cpp)

### cses-inversion-probability

Semantic oracle and local fixtures. [Inversion Probability](https://cses.fi/problemset/task/1728/) · [Adapter source](../examples/judges/cses_inversion_probability.cpp)

### cses-inversion-sorting

Interactive judge, semantic oracle, and local fixtures. [Inversion Sorting](https://cses.fi/problemset/task/3140/) · [Adapter source](../examples/judges/cses_inversion_sorting.cpp)

### cses-josephus-problem-i

Semantic oracle and local fixtures. [Josephus Problem I](https://cses.fi/problemset/task/2162/) · [Adapter source](../examples/judges/cses_josephus_problem_i.cpp)

### cses-josephus-problem-ii

Semantic oracle and local fixtures. [Josephus Problem II](https://cses.fi/problemset/task/2163/) · [Adapter source](../examples/judges/cses_josephus_problem_ii.cpp)

### cses-josephus-queries

Semantic oracle and local fixtures. [Josephus Queries](https://cses.fi/problemset/task/2164/) · [Adapter source](../examples/judges/cses_josephus_queries.cpp)

### cses-k-subset-sums-i

Semantic oracle and local fixtures. [K Subset Sums I](https://cses.fi/problemset/task/3108/) · [Adapter source](../examples/judges/cses_k_subset_sums_i.cpp)

### cses-k-subset-sums-ii

Semantic oracle and local fixtures. [K Subset Sums II](https://cses.fi/problemset/task/3109/) · [Adapter source](../examples/judges/cses_k_subset_sums_ii.cpp)

### cses-k-subset-xors

Semantic oracle and local fixtures. [K Subset Xors](https://cses.fi/problemset/task/3192/) · [Adapter source](../examples/judges/cses_k_subset_xors.cpp)

### cses-k-th-highest-score

Interactive judge, semantic oracle, and local fixtures. [K-th Highest Score](https://cses.fi/problemset/task/3305/) · [Adapter source](../examples/judges/cses_k_th_highest_score.cpp)

### cses-knight-moves-grid

Semantic oracle and local fixtures. [Knight Moves Grid](https://cses.fi/problemset/task/3217/) · [Adapter source](../examples/judges/cses_knight_moves_grid.cpp)

### cses-knight-moves-queries

Semantic oracle and local fixtures. [Knight Moves Queries](https://cses.fi/problemset/task/3218/) · [Adapter source](../examples/judges/cses_knight_moves_queries.cpp)

### cses-knights-tour

Semantic oracle and local fixtures. [Knight's Tour](https://cses.fi/problemset/task/1689/) · [Adapter source](../examples/judges/cses_knights_tour.cpp)

### cses-knuth-division

Semantic oracle and local fixtures. [Knuth Division](https://cses.fi/problemset/task/2088/) · [Adapter source](../examples/judges/cses_knuth_division.cpp)

### cses-labyrinth

Semantic oracle and local fixtures. [Labyrinth](https://cses.fi/problemset/task/1193/) · [Adapter source](../examples/judges/cses_labyrinth.cpp)

### cses-letter-pair-move-game

Semantic oracle and local fixtures. [Letter Pair Move Game](https://cses.fi/problemset/task/2427/) · [Adapter source](../examples/judges/cses_letter_pair_move_game.cpp)

### cses-line-segments-trace-i

Semantic oracle and local fixtures. [Line Segments Trace I](https://cses.fi/problemset/task/3427/) · [Adapter source](../examples/judges/cses_line_segments_trace_i.cpp)

### cses-line-segments-trace-ii

Semantic oracle and local fixtures. [Line Segments Trace II](https://cses.fi/problemset/task/3428/) · [Adapter source](../examples/judges/cses_line_segments_trace_ii.cpp)

### cses-lines-and-queries-i

Semantic oracle and local fixtures. [Lines and Queries I](https://cses.fi/problemset/task/3429/) · [Adapter source](../examples/judges/cses_lines_and_queries_i.cpp)

### cses-lines-and-queries-ii

Semantic oracle and local fixtures. [Lines and Queries II](https://cses.fi/problemset/task/3430/) · [Adapter source](../examples/judges/cses_lines_and_queries_ii.cpp)

### cses-list-of-sums

Semantic oracle and local fixtures. [List of Sums](https://cses.fi/problemset/task/2414/) · [Adapter source](../examples/judges/cses_list_of_sums.cpp)

### cses-list-removals

Semantic oracle and local fixtures. [List Removals](https://cses.fi/problemset/task/1749/) · [Adapter source](../examples/judges/cses_list_removals.cpp)

### cses-longest-common-subsequence

Semantic oracle and local fixtures. [Longest Common Subsequence](https://cses.fi/problemset/task/3403/) · [Adapter source](../examples/judges/cses_longest_common_subsequence.cpp)

### cses-longest-flight-route

Semantic oracle and local fixtures. [CSES Longest Flight Route](https://cses.fi/problemset/task/1680/) · [Adapter source](../examples/judges/cses_longest_flight_route.cpp)

### cses-longest-palindrome

Semantic oracle and local fixtures. [Longest Palindrome](https://cses.fi/problemset/task/1111/) · [Adapter source](../examples/judges/cses_longest_palindrome.cpp)

### cses-mail-delivery

Semantic oracle and local fixtures. [CSES Mail Delivery](https://cses.fi/problemset/task/1691/) · [Adapter source](../examples/judges/cses_mail_delivery.cpp)

### cses-maximum-average-subarrays

Semantic oracle and local fixtures. [Maximum Average Subarrays](https://cses.fi/problemset/task/3301/) · [Adapter source](../examples/judges/cses_maximum_average_subarrays.cpp)

### cses-maximum-building-i

Semantic oracle and local fixtures. [Maximum Building I](https://cses.fi/problemset/task/1147/) · [Adapter source](../examples/judges/cses_maximum_building_i.cpp)

### cses-maximum-building-ii

Semantic oracle and local fixtures. [Maximum Building II](https://cses.fi/problemset/task/1148/) · [Adapter source](../examples/judges/cses_maximum_building_ii.cpp)

### cses-maximum-manhattan-distances

Semantic oracle and local fixtures. [Maximum Manhattan Distances](https://cses.fi/problemset/task/3410/) · [Adapter source](../examples/judges/cses_maximum_manhattan_distances.cpp)

### cses-maximum-subarray-sum

Semantic oracle and local fixtures. [Maximum Subarray Sum](https://cses.fi/problemset/task/1643/) · [Adapter source](../examples/judges/cses_maximum_subarray_sum.cpp)

### cses-maximum-subarray-sum-ii

Semantic oracle and local fixtures. [Maximum Subarray Sum II](https://cses.fi/problemset/task/1644/) · [Adapter source](../examples/judges/cses_maximum_subarray_sum_ii.cpp)

### cses-maximum-xor-subarray

Semantic oracle and local fixtures. [Maximum Xor Subarray](https://cses.fi/problemset/task/1655/) · [Adapter source](../examples/judges/cses_maximum_xor_subarray.cpp)

### cses-maximum-xor-subset

Semantic oracle and local fixtures. [Maximum Xor Subset](https://cses.fi/problemset/task/3191/) · [Adapter source](../examples/judges/cses_maximum_xor_subset.cpp)

### cses-meet-in-the-middle

Semantic oracle and local fixtures. [Meet in the Middle](https://cses.fi/problemset/task/1628/) · [Adapter source](../examples/judges/cses_meet_in_the_middle.cpp)

### cses-mex-grid-construction

Semantic oracle and local fixtures. [Mex Grid Construction](https://cses.fi/problemset/task/3419/) · [Adapter source](../examples/judges/cses_mex_grid_construction.cpp)

### cses-mex-grid-queries

Semantic oracle and local fixtures. [Mex Grid Queries](https://cses.fi/problemset/task/1157/) · [Adapter source](../examples/judges/cses_mex_grid_queries.cpp)

### cses-minimal-grid-path

Semantic oracle and local fixtures. [Minimal Grid Path](https://cses.fi/problemset/task/3359/) · [Adapter source](../examples/judges/cses_minimal_grid_path.cpp)

### cses-minimal-rotation

Semantic oracle and local fixtures. [Minimal Rotation](https://cses.fi/problemset/task/1110/) · [Adapter source](../examples/judges/cses_minimal_rotation.cpp)

### cses-minimizing-coins

Semantic oracle and local fixtures. [Minimizing Coins](https://cses.fi/problemset/task/1634/) · [Adapter source](../examples/judges/cses_minimizing_coins.cpp)

### cses-minimum-cost-pairs

Semantic oracle and local fixtures. [Minimum Cost Pairs](https://cses.fi/problemset/task/3402/) · [Adapter source](../examples/judges/cses_minimum_cost_pairs.cpp)

### cses-minimum-euclidean-distance

Semantic oracle and local fixtures. [Minimum Euclidean Distance](https://cses.fi/problemset/task/2194/) · [Adapter source](../examples/judges/cses_minimum_euclidean_distance.cpp)

### cses-missing-coin-sum

Semantic oracle and local fixtures. [Missing Coin Sum](https://cses.fi/problemset/task/2183/) · [Adapter source](../examples/judges/cses_missing_coin_sum.cpp)

### cses-missing-coin-sum-queries

Semantic oracle and local fixtures. [Missing Coin Sum Queries](https://cses.fi/problemset/task/2184/) · [Adapter source](../examples/judges/cses_missing_coin_sum_queries.cpp)

### cses-missing-number

Semantic oracle and local fixtures. [Missing Number](https://cses.fi/problemset/task/1083/) · [Adapter source](../examples/judges/cses_missing_number.cpp)

### cses-money-sums

Semantic oracle and local fixtures. [Money Sums](https://cses.fi/problemset/task/1745/) · [Adapter source](../examples/judges/cses_money_sums.cpp)

### cses-monotone-subsequences

Semantic oracle and local fixtures. [Monotone Subsequences](https://cses.fi/problemset/task/2215/) · [Adapter source](../examples/judges/cses_monotone_subsequences.cpp)

### cses-monster-game-i

Semantic oracle and local fixtures. [Monster Game I](https://cses.fi/problemset/task/2084/) · [Adapter source](../examples/judges/cses_monster_game_i.cpp)

### cses-monster-game-ii

Semantic oracle and local fixtures. [Monster Game II](https://cses.fi/problemset/task/2085/) · [Adapter source](../examples/judges/cses_monster_game_ii.cpp)

### cses-monsters

Semantic oracle and local fixtures. [CSES Monsters](https://cses.fi/problemset/task/1194/) · [Adapter source](../examples/judges/cses_monsters.cpp)

### cses-mountain-range

Semantic oracle and local fixtures. [Mountain Range](https://cses.fi/problemset/task/3314/) · [Adapter source](../examples/judges/cses_mountain_range.cpp)

### cses-movie-festival

Semantic oracle and local fixtures. [Movie Festival](https://cses.fi/problemset/task/1629/) · [Adapter source](../examples/judges/cses_movie_festival.cpp)

### cses-movie-festival-ii

Semantic oracle and local fixtures. [Movie Festival II](https://cses.fi/problemset/task/1632/) · [Adapter source](../examples/judges/cses_movie_festival_ii.cpp)

### cses-movie-festival-queries

Semantic oracle and local fixtures. [Movie Festival Queries](https://cses.fi/problemset/task/1664/) · [Adapter source](../examples/judges/cses_movie_festival_queries.cpp)

### cses-moving-robots

Semantic oracle and local fixtures. [Moving Robots](https://cses.fi/problemset/task/1726/) · [Adapter source](../examples/judges/cses_moving_robots.cpp)

### cses-mst-edge-check

Semantic oracle and local fixtures. [MST Edge Check](https://cses.fi/problemset/task/3407/) · [Adapter source](../examples/judges/cses_mst_edge_check.cpp)

### cses-mst-edge-cost

Semantic oracle and local fixtures. [MST Edge Cost](https://cses.fi/problemset/task/3409/) · [Adapter source](../examples/judges/cses_mst_edge_cost.cpp)

### cses-mst-edge-set-check

Semantic oracle and local fixtures. [MST Edge Set Check](https://cses.fi/problemset/task/3408/) · [Adapter source](../examples/judges/cses_mst_edge_set_check.cpp)

### cses-multiplication-table

Semantic oracle and local fixtures. [Multiplication Table](https://cses.fi/problemset/task/2422/) · [Adapter source](../examples/judges/cses_multiplication_table.cpp)

### cses-nearest-campsites-i

Semantic oracle and local fixtures. [Nearest Campsites I](https://cses.fi/problemset/task/3306/) · [Adapter source](../examples/judges/cses_nearest_campsites_i.cpp)

### cses-nearest-campsites-ii

Semantic oracle and local fixtures. [Nearest Campsites II](https://cses.fi/problemset/task/3307/) · [Adapter source](../examples/judges/cses_nearest_campsites_ii.cpp)

### cses-nearest-shops

Semantic oracle and local fixtures. [Nearest Shops](https://cses.fi/problemset/task/3303/) · [Adapter source](../examples/judges/cses_nearest_shops.cpp)

### cses-nearest-smaller-values

Semantic oracle and local fixtures. [Nearest Smaller Values](https://cses.fi/problemset/task/1645/) · [Adapter source](../examples/judges/cses_nearest_smaller_values.cpp)

### cses-necessary-cities

Semantic oracle and local fixtures. [Necessary Cities](https://cses.fi/problemset/task/2077/) · [Adapter source](../examples/judges/cses_necessary_cities.cpp)

### cses-necessary-roads

Semantic oracle and local fixtures. [Necessary Roads](https://cses.fi/problemset/task/2076/) · [Adapter source](../examples/judges/cses_necessary_roads.cpp)

### cses-nested-ranges-check

Semantic oracle and local fixtures. [Nested Ranges Check](https://cses.fi/problemset/task/2168/) · [Adapter source](../examples/judges/cses_nested_ranges_check.cpp)

### cses-nested-ranges-count

Semantic oracle and local fixtures. [Nested Ranges Count](https://cses.fi/problemset/task/2169/) · [Adapter source](../examples/judges/cses_nested_ranges_count.cpp)

### cses-network-breakdown

Semantic oracle and local fixtures. [Network Breakdown](https://cses.fi/problemset/task/1677/) · [Adapter source](../examples/judges/cses_network_breakdown.cpp)

### cses-network-renovation

Semantic oracle and local fixtures. [Network Renovation](https://cses.fi/problemset/task/1704/) · [Adapter source](../examples/judges/cses_network_renovation.cpp)

### cses-new-flight-routes

Semantic oracle and local fixtures. [New Flight Routes](https://cses.fi/problemset/task/1685/) · [Adapter source](../examples/judges/cses_new_flight_routes.cpp)

### cses-new-roads-queries

Semantic oracle and local fixtures. [New Roads Queries](https://cses.fi/problemset/task/2101/) · [Adapter source](../examples/judges/cses_new_roads_queries.cpp)

### cses-next-prime

Semantic oracle and local fixtures. [Next Prime](https://cses.fi/problemset/task/3396/) · [Adapter source](../examples/judges/cses_next_prime.cpp)

### cses-nim-game-i

Semantic oracle and local fixtures. [Nim Game I](https://cses.fi/problemset/task/1730/) · [Adapter source](../examples/judges/cses_nim_game_i.cpp)

### cses-nim-game-ii

Semantic oracle and local fixtures. [Nim Game II](https://cses.fi/problemset/task/1098/) · [Adapter source](../examples/judges/cses_nim_game_ii.cpp)

### cses-number-of-subset-xors

Semantic oracle and local fixtures. [Number of Subset Xors](https://cses.fi/problemset/task/3211/) · [Adapter source](../examples/judges/cses_number_of_subset_xors.cpp)

### cses-number-spiral

Semantic oracle and local fixtures. [Number Spiral](https://cses.fi/problemset/task/1071/) · [Adapter source](../examples/judges/cses_number_spiral.cpp)

### cses-one-bit-positions

Semantic oracle and local fixtures. [One Bit Positions](https://cses.fi/problemset/task/2112/) · [Adapter source](../examples/judges/cses_one_bit_positions.cpp)

### cses-orthogonal-intersections

Semantic oracle and local fixtures. [Intersection Points](https://cses.fi/problemset/task/1740/) · [Adapter source](../examples/judges/cses_orthogonal_intersections.cpp)

### cses-palindrome-queries

Semantic oracle and local fixtures. [Palindrome Queries](https://cses.fi/problemset/task/2420/) · [Adapter source](../examples/judges/cses_palindrome_queries.cpp)

### cses-palindrome-reorder

Semantic oracle and local fixtures. [Palindrome Reorder](https://cses.fi/problemset/task/1755/) · [Adapter source](../examples/judges/cses_palindrome_reorder.cpp)

### cses-parcel-delivery

Semantic oracle and local fixtures. [Parcel Delivery](https://cses.fi/problemset/task/2121/) · [Adapter source](../examples/judges/cses_parcel_delivery.cpp)

### cses-path-queries

Semantic oracle and local fixtures. [Path Queries](https://cses.fi/problemset/task/1138/) · [Adapter source](../examples/judges/cses_path_queries.cpp)

### cses-path-queries-ii

Semantic oracle and local fixtures. [Path Queries II](https://cses.fi/problemset/task/2134/) · [Adapter source](../examples/judges/cses_path_queries_ii.cpp)

### cses-pattern-positions

Semantic oracle and local fixtures. [Pattern Positions](https://cses.fi/problemset/task/2104/) · [Adapter source](../examples/judges/cses_pattern_positions.cpp)

### cses-permutation-inversions

Semantic oracle and local fixtures. [Permutation Inversions](https://cses.fi/problemset/task/2229/) · [Adapter source](../examples/judges/cses_permutation_inversions.cpp)

### cses-permutation-order

Semantic oracle and local fixtures. [Permutation Order](https://cses.fi/problemset/task/3397/) · [Adapter source](../examples/judges/cses_permutation_order.cpp)

### cses-permutation-prime-sums

Semantic oracle and local fixtures. [Permutation Prime Sums](https://cses.fi/problemset/task/3423/) · [Adapter source](../examples/judges/cses_permutation_prime_sums.cpp)

### cses-permutation-rounds

Semantic oracle and local fixtures. [Permutation Rounds](https://cses.fi/problemset/task/3398/) · [Adapter source](../examples/judges/cses_permutation_rounds.cpp)

### cses-permutation-subsequence

Semantic oracle and local fixtures. [Permutation Subsequence](https://cses.fi/problemset/task/3404/) · [Adapter source](../examples/judges/cses_permutation_subsequence.cpp)

### cses-permutations

Semantic oracle and local fixtures. [Permutations](https://cses.fi/problemset/task/1070/) · [Adapter source](../examples/judges/cses_permutations.cpp)

### cses-permuted-binary-strings

Interactive judge, semantic oracle, and local fixtures. [Permuted Binary Strings](https://cses.fi/problemset/task/3228/) · [Adapter source](../examples/judges/cses_permuted_binary_strings.cpp)

### cses-pizzeria-queries

Semantic oracle and local fixtures. [Pizzeria Queries](https://cses.fi/problemset/task/2206/) · [Adapter source](../examples/judges/cses_pizzeria_queries.cpp)

### cses-planets-and-kingdoms

Semantic oracle and local fixtures. [Planets and Kingdoms](https://cses.fi/problemset/task/1683/) · [Adapter source](../examples/judges/cses_planets_and_kingdoms.cpp)

### cses-planets-cycles

Semantic oracle and local fixtures. [CSES Planets Cycles](https://cses.fi/problemset/task/1751) · [Adapter source](../examples/judges/cses_planets_cycles.cpp)

### cses-planets-queries-i

Semantic oracle and local fixtures. [CSES Planets Queries I](https://cses.fi/problemset/task/1750) · [Adapter source](../examples/judges/cses_planets_queries_i.cpp)

### cses-planets-queries-ii

Semantic oracle and local fixtures. [CSES Planets Queries II](https://cses.fi/problemset/task/1160) · [Adapter source](../examples/judges/cses_planets_queries_ii.cpp)

### cses-playlist

Semantic oracle and local fixtures. [Playlist](https://cses.fi/problemset/task/1141/) · [Adapter source](../examples/judges/cses_playlist.cpp)

### cses-point-in-polygon

Semantic oracle and local fixtures. [Point in Polygon](https://cses.fi/problemset/task/2192/) · [Adapter source](../examples/judges/cses_point_in_polygon.cpp)

### cses-point-location-test

Semantic oracle and local fixtures. [Point Location Test](https://cses.fi/problemset/task/2189/) · [Adapter source](../examples/judges/cses_point_location_test.cpp)

### cses-polygon-area

Semantic oracle and local fixtures. [Polygon Area](https://cses.fi/problemset/task/2191/) · [Adapter source](../examples/judges/cses_polygon_area.cpp)

### cses-polygon-lattice-points

Semantic oracle and local fixtures. [Polygon Lattice Points](https://cses.fi/problemset/task/2193/) · [Adapter source](../examples/judges/cses_polygon_lattice_points.cpp)

### cses-prefix-sum-queries

Semantic oracle and local fixtures. [Prefix Sum Queries](https://cses.fi/problemset/task/2166/) · [Adapter source](../examples/judges/cses_prefix_sum_queries.cpp)

### cses-prime-multiples

Semantic oracle and local fixtures. [Prime Multiples](https://cses.fi/problemset/task/2185/) · [Adapter source](../examples/judges/cses_prime_multiples.cpp)

### cses-programmers-and-artists

Semantic oracle and local fixtures. [Programmers and Artists](https://cses.fi/problemset/task/2426/) · [Adapter source](../examples/judges/cses_programmers_and_artists.cpp)

### cses-projects

Semantic oracle and local fixtures. [Projects](https://cses.fi/problemset/task/1140/) · [Adapter source](../examples/judges/cses_projects.cpp)

### cses-prufer-code

Semantic oracle and local fixtures. [Prüfer Code](https://cses.fi/problemset/task/1134/) · [Adapter source](../examples/judges/cses_prufer_code.cpp)

### cses-pyramid-array

Semantic oracle and local fixtures. [Pyramid Array](https://cses.fi/problemset/task/1747/) · [Adapter source](../examples/judges/cses_pyramid_array.cpp)

### cses-raab-game-i

Semantic oracle and local fixtures. [Raab Game I](https://cses.fi/problemset/task/3399/) · [Adapter source](../examples/judges/cses_raab_game_i.cpp)

### cses-raab-game-ii

Semantic oracle and local fixtures. [Raab Game II](https://cses.fi/problemset/task/3400/) · [Adapter source](../examples/judges/cses_raab_game_ii.cpp)

### cses-range-interval-queries

Semantic oracle and local fixtures. [Range Interval Queries](https://cses.fi/problemset/task/3163/) · [Adapter source](../examples/judges/cses_range_interval_queries.cpp)

### cses-range-queries-and-copies

Semantic oracle and local fixtures. [Range Queries and Copies](https://cses.fi/problemset/task/1737/) · [Adapter source](../examples/judges/cses_range_queries_and_copies.cpp)

### cses-range-update-queries

Semantic oracle and local fixtures. [Range Update Queries](https://cses.fi/problemset/task/1651/) · [Adapter source](../examples/judges/cses_range_update_queries.cpp)

### cses-range-updates-and-sums

Semantic oracle and local fixtures. [Range Updates and Sums](https://cses.fi/problemset/task/1735/) · [Adapter source](../examples/judges/cses_range_updates_and_sums.cpp)

### cses-range-xor

Semantic oracle and local fixtures. [Range Xor Queries](https://cses.fi/problemset/task/1650/) · [Adapter source](../examples/judges/cses_range_xor.cpp)

### cses-reachability-queries

Semantic oracle and local fixtures. [Reachability Queries](https://cses.fi/problemset/task/2143/) · [Adapter source](../examples/judges/cses_reachability_queries.cpp)

### cses-reachable-nodes

Semantic oracle and local fixtures. [Reachable Nodes](https://cses.fi/problemset/task/2138/) · [Adapter source](../examples/judges/cses_reachable_nodes.cpp)

### cses-reading-books

Semantic oracle and local fixtures. [Reading Books](https://cses.fi/problemset/task/1631/) · [Adapter source](../examples/judges/cses_reading_books.cpp)

### cses-rectangle-cutting

Semantic oracle and local fixtures. [Rectangle Cutting](https://cses.fi/problemset/task/1744/) · [Adapter source](../examples/judges/cses_rectangle_cutting.cpp)

### cses-removal-game

Semantic oracle and local fixtures. [Removal Game](https://cses.fi/problemset/task/1097/) · [Adapter source](../examples/judges/cses_removal_game.cpp)

### cses-removing-digits

Semantic oracle and local fixtures. [Removing Digits](https://cses.fi/problemset/task/1637/) · [Adapter source](../examples/judges/cses_removing_digits.cpp)

### cses-removing-digits-ii

Semantic oracle and local fixtures. [Removing Digits II](https://cses.fi/problemset/task/2174/) · [Adapter source](../examples/judges/cses_removing_digits_ii.cpp)

### cses-repeating-substring

Semantic oracle and local fixtures. [Repeating Substring](https://cses.fi/problemset/task/2106/) · [Adapter source](../examples/judges/cses_repeating_substring.cpp)

### cses-repetitions

Semantic oracle and local fixtures. [Repetitions](https://cses.fi/problemset/task/1069/) · [Adapter source](../examples/judges/cses_repetitions.cpp)

### cses-replace-with-difference

Semantic oracle and local fixtures. [Replace with Difference](https://cses.fi/problemset/task/3159/) · [Adapter source](../examples/judges/cses_replace_with_difference.cpp)

### cses-required-substring

Semantic oracle and local fixtures. [Required Substring](https://cses.fi/problemset/task/1112/) · [Adapter source](../examples/judges/cses_required_substring.cpp)

### cses-restaurant-customers

Semantic oracle and local fixtures. [Restaurant Customers](https://cses.fi/problemset/task/1619/) · [Adapter source](../examples/judges/cses_restaurant_customers.cpp)

### cses-reversal-sorting

Semantic oracle and local fixtures. [Reversal Sorting](https://cses.fi/problemset/task/2075/) · [Adapter source](../examples/judges/cses_reversal_sorting.cpp)

### cses-reversals-and-sums

Semantic oracle and local fixtures. [Reversals and Sums](https://cses.fi/problemset/task/2074/) · [Adapter source](../examples/judges/cses_reversals_and_sums.cpp)

### cses-road-construction

Semantic oracle and local fixtures. [Road Construction](https://cses.fi/problemset/task/1676/) · [Adapter source](../examples/judges/cses_road_construction.cpp)

### cses-robot-path

Semantic oracle and local fixtures. [Robot Path](https://cses.fi/problemset/task/1742/) · [Adapter source](../examples/judges/cses_robot_path.cpp)

### cses-room-allocation

Semantic oracle and local fixtures. [Room Allocation](https://cses.fi/problemset/task/1164/) · [Adapter source](../examples/judges/cses_room_allocation.cpp)

### cses-round-trip

Semantic oracle and local fixtures. [Round Trip](https://cses.fi/problemset/task/1669/) · [Adapter source](../examples/judges/cses_round_trip.cpp)

### cses-round-trip-ii

Semantic oracle and local fixtures. [Round Trip II](https://cses.fi/problemset/task/1678/) · [Adapter source](../examples/judges/cses_round_trip_ii.cpp)

### cses-salary-queries

Semantic oracle and local fixtures. [Salary Queries](https://cses.fi/problemset/task/1144/) · [Adapter source](../examples/judges/cses_salary_queries.cpp)

### cses-same-sum-subsets

Semantic oracle and local fixtures. [Same Sum Subsets](https://cses.fi/problemset/task/3425/) · [Adapter source](../examples/judges/cses_same_sum_subsets.cpp)

### cses-school-dance

Semantic oracle and local fixtures. [CSES School Dance](https://cses.fi/problemset/task/1696/) · [Adapter source](../examples/judges/cses_school_dance.cpp)

### cses-school-excursion

Semantic oracle and local fixtures. [School Excursion](https://cses.fi/problemset/task/1706/) · [Adapter source](../examples/judges/cses_school_excursion.cpp)

### cses-segment-intersection

Semantic oracle and local fixtures. [Line Segment Intersection](https://cses.fi/problemset/task/2190/) · [Adapter source](../examples/judges/cses_segment_intersection.cpp)

### cses-shortest-routes-i

Semantic oracle and local fixtures. [Shortest Routes I](https://cses.fi/problemset/task/1671/) · [Adapter source](../examples/judges/cses_shortest_routes_i.cpp)

### cses-shortest-routes-ii

Semantic oracle and local fixtures. [Shortest Routes II](https://cses.fi/problemset/task/1672/) · [Adapter source](../examples/judges/cses_shortest_routes_ii.cpp)

### cses-shortest-subsequence

Semantic oracle and local fixtures. [Shortest Subsequence](https://cses.fi/problemset/task/1087/) · [Adapter source](../examples/judges/cses_shortest_subsequence.cpp)

### cses-signal-processing

Semantic oracle and local fixtures. [Signal Processing](https://cses.fi/problemset/task/2113/) · [Adapter source](../examples/judges/cses_signal_processing.cpp)

### cses-sliding-window-advertisement

Semantic oracle and local fixtures. [Sliding Window Advertisement](https://cses.fi/problemset/task/3227/) · [Adapter source](../examples/judges/cses_sliding_window_advertisement.cpp)

### cses-sliding-window-cost

Semantic oracle and local fixtures. [Sliding Window Cost](https://cses.fi/problemset/task/1077/) · [Adapter source](../examples/judges/cses_sliding_window_cost.cpp)

### cses-sliding-window-distinct-values

Semantic oracle and local fixtures. [Sliding Window Distinct Values](https://cses.fi/problemset/task/3222/) · [Adapter source](../examples/judges/cses_sliding_window_distinct_values.cpp)

### cses-sliding-window-inversions

Semantic oracle and local fixtures. [Sliding Window Inversions](https://cses.fi/problemset/task/3223/) · [Adapter source](../examples/judges/cses_sliding_window_inversions.cpp)

### cses-sliding-window-median

Semantic oracle and local fixtures. [Sliding Window Median](https://cses.fi/problemset/task/1076/) · [Adapter source](../examples/judges/cses_sliding_window_median.cpp)

### cses-sliding-window-mex

Semantic oracle and local fixtures. [Sliding Window Mex](https://cses.fi/problemset/task/3219/) · [Adapter source](../examples/judges/cses_sliding_window_mex.cpp)

### cses-sliding-window-minimum

Semantic oracle and local fixtures. [Sliding Window Minimum](https://cses.fi/problemset/task/3221/) · [Adapter source](../examples/judges/cses_sliding_window_minimum.cpp)

### cses-sliding-window-mode

Semantic oracle and local fixtures. [Sliding Window Mode](https://cses.fi/problemset/task/3224/) · [Adapter source](../examples/judges/cses_sliding_window_mode.cpp)

### cses-sliding-window-or

Semantic oracle and local fixtures. [Sliding Window Or](https://cses.fi/problemset/task/3405/) · [Adapter source](../examples/judges/cses_sliding_window_or.cpp)

### cses-sliding-window-sum

Semantic oracle and local fixtures. [Sliding Window Sum](https://cses.fi/problemset/task/3220/) · [Adapter source](../examples/judges/cses_sliding_window_sum.cpp)

### cses-sliding-window-xor

Semantic oracle and local fixtures. [Sliding Window Xor](https://cses.fi/problemset/task/3426/) · [Adapter source](../examples/judges/cses_sliding_window_xor.cpp)

### cses-sorting-methods

Semantic oracle and local fixtures. [Sorting Methods](https://cses.fi/problemset/task/1162/) · [Adapter source](../examples/judges/cses_sorting_methods.cpp)

### cses-sos-bit-problem

Semantic oracle and local fixtures. [SOS Bit Problem](https://cses.fi/problemset/task/1654/) · [Adapter source](../examples/judges/cses_sos_bit_problem.cpp)

### cses-special-substrings

Semantic oracle and local fixtures. [Special Substrings](https://cses.fi/problemset/task/2186/) · [Adapter source](../examples/judges/cses_special_substrings.cpp)

### cses-split-into-two-paths

Semantic oracle and local fixtures. [Split into Two Paths](https://cses.fi/problemset/task/3358/) · [Adapter source](../examples/judges/cses_split_into_two_paths.cpp)

### cses-square-subsets

Semantic oracle and local fixtures. [Square Subsets](https://cses.fi/problemset/task/3193/) · [Adapter source](../examples/judges/cses_square_subsets.cpp)

### cses-stack-weights

Semantic oracle and local fixtures. [Stack Weights](https://cses.fi/problemset/task/2425/) · [Adapter source](../examples/judges/cses_stack_weights.cpp)

### cses-stair-game

Semantic oracle and local fixtures. [Stair Game](https://cses.fi/problemset/task/1099/) · [Adapter source](../examples/judges/cses_stair_game.cpp)

### cses-static-range-minimum

Semantic oracle and local fixtures. [Static Range Minimum Queries](https://cses.fi/problemset/task/1647/) · [Adapter source](../examples/judges/cses_static_range_minimum.cpp) · [Booklet adapter](../print/adapters/cses_static_range_minimum.cpp)

### cses-static-range-sum

Semantic oracle and local fixtures. [Static Range Sum Queries](https://cses.fi/problemset/task/1646/) · [Adapter source](../examples/judges/cses_static_range_sum.cpp)

### cses-stick-difference

Semantic oracle and local fixtures. [Stick Difference](https://cses.fi/problemset/task/3401/) · [Adapter source](../examples/judges/cses_stick_difference.cpp)

### cses-stick-divisions

Semantic oracle and local fixtures. [Stick Divisions](https://cses.fi/problemset/task/1161/) · [Adapter source](../examples/judges/cses_stick_divisions.cpp)

### cses-stick-game

Semantic oracle and local fixtures. [Stick Game](https://cses.fi/problemset/task/1729/) · [Adapter source](../examples/judges/cses_stick_game.cpp)

### cses-stick-lengths

Semantic oracle and local fixtures. [Stick Lengths](https://cses.fi/problemset/task/1074/) · [Adapter source](../examples/judges/cses_stick_lengths.cpp)

### cses-string-functions

Semantic oracle and local fixtures. [String Functions](https://cses.fi/problemset/task/2107/) · [Adapter source](../examples/judges/cses_string_functions.cpp)

### cses-string-reorder

Semantic oracle and local fixtures. [String Reorder](https://cses.fi/problemset/task/1743/) · [Adapter source](../examples/judges/cses_string_reorder.cpp)

### cses-string-transform

Semantic oracle and local fixtures. [String Transform](https://cses.fi/problemset/task/1113/) · [Adapter source](../examples/judges/cses_string_transform.cpp)

### cses-strongly-connected-edges

Semantic oracle and local fixtures. [Strongly Connected Edges](https://cses.fi/problemset/task/2177/) · [Adapter source](../examples/judges/cses_strongly_connected_edges.cpp)

### cses-subarray-divisibility

Semantic oracle and local fixtures. [Subarray Divisibility](https://cses.fi/problemset/task/1662/) · [Adapter source](../examples/judges/cses_subarray_divisibility.cpp)

### cses-subarray-squares

Semantic oracle and local fixtures. [Subarray Squares](https://cses.fi/problemset/task/2086/) · [Adapter source](../examples/judges/cses_subarray_squares.cpp)

### cses-subarray-sum-constraints

Semantic oracle and local fixtures. [Subarray Sum Constraints](https://cses.fi/problemset/task/3294/) · [Adapter source](../examples/judges/cses_subarray_sum_constraints.cpp)

### cses-subarray-sum-queries

Semantic oracle and local fixtures. [Subarray Sum Queries](https://cses.fi/problemset/task/1190/) · [Adapter source](../examples/judges/cses_subarray_sum_queries.cpp)

### cses-subarray-sum-queries-ii

Semantic oracle and local fixtures. [Subarray Sum Queries II](https://cses.fi/problemset/task/3226/) · [Adapter source](../examples/judges/cses_subarray_sum_queries_ii.cpp)

### cses-subarray-sums-i

Semantic oracle and local fixtures. [Subarray Sums I](https://cses.fi/problemset/task/1660/) · [Adapter source](../examples/judges/cses_subarray_sums_i.cpp)

### cses-subarray-sums-ii

Semantic oracle and local fixtures. [Subarray Sums II](https://cses.fi/problemset/task/1661/) · [Adapter source](../examples/judges/cses_subarray_sums_ii.cpp)

### cses-subordinates

Semantic oracle and local fixtures. [Subordinates](https://cses.fi/problemset/task/1674/) · [Adapter source](../examples/judges/cses_subordinates.cpp)

### cses-subsets-with-fixed-average

Semantic oracle and local fixtures. [Subsets with Fixed Average](https://cses.fi/problemset/task/3302/) · [Adapter source](../examples/judges/cses_subsets_with_fixed_average.cpp)

### cses-substring-distribution

Semantic oracle and local fixtures. [Substring Distribution](https://cses.fi/problemset/task/2110/) · [Adapter source](../examples/judges/cses_substring_distribution.cpp)

### cses-substring-order-i

Semantic oracle and local fixtures. [Substring Order I](https://cses.fi/problemset/task/2108/) · [Adapter source](../examples/judges/cses_substring_order_i.cpp)

### cses-substring-order-ii

Semantic oracle and local fixtures. [Substring Order II](https://cses.fi/problemset/task/2109/) · [Adapter source](../examples/judges/cses_substring_order_ii.cpp)

### cses-substring-reversals

Semantic oracle and local fixtures. [Substring Reversals](https://cses.fi/problemset/task/2073/) · [Adapter source](../examples/judges/cses_substring_reversals.cpp)

### cses-subtree-queries

Semantic oracle and local fixtures. [Subtree Queries](https://cses.fi/problemset/task/1137/) · [Adapter source](../examples/judges/cses_subtree_queries.cpp)

### cses-sum-of-divisors

Semantic oracle and local fixtures. [Sum of Divisors](https://cses.fi/problemset/task/1082/) · [Adapter source](../examples/judges/cses_sum_of_divisors.cpp)

### cses-sum-of-four-squares

Semantic oracle and local fixtures. [Sum of Four Squares](https://cses.fi/problemset/task/3355/) · [Adapter source](../examples/judges/cses_sum_of_four_squares.cpp)

### cses-sum-of-four-values

Semantic oracle and local fixtures. [Sum of Four Values](https://cses.fi/problemset/task/1642/) · [Adapter source](../examples/judges/cses_sum_of_four_values.cpp)

### cses-sum-of-three-values

Semantic oracle and local fixtures. [Sum of Three Values](https://cses.fi/problemset/task/1641/) · [Adapter source](../examples/judges/cses_sum_of_three_values.cpp)

### cses-sum-of-two-values

Semantic oracle and local fixtures. [Sum of Two Values](https://cses.fi/problemset/task/1640/) · [Adapter source](../examples/judges/cses_sum_of_two_values.cpp)

### cses-swap-game

Semantic oracle and local fixtures. [Swap Game](https://cses.fi/problemset/task/1670/) · [Adapter source](../examples/judges/cses_swap_game.cpp)

### cses-swap-round-sorting

Semantic oracle and local fixtures. [Swap Round Sorting](https://cses.fi/problemset/task/1698/) · [Adapter source](../examples/judges/cses_swap_round_sorting.cpp)

### cses-system-of-linear-equations

Semantic oracle and local fixtures. [System of Linear Equations](https://cses.fi/problemset/task/3154/) · [Adapter source](../examples/judges/cses_system_of_linear_equations.cpp)

### cses-task-assignment

Semantic oracle and local fixtures. [Task Assignment](https://cses.fi/problemset/task/2129/) · [Adapter source](../examples/judges/cses_task_assignment.cpp)

### cses-tasks-and-deadlines

Semantic oracle and local fixtures. [Tasks and Deadlines](https://cses.fi/problemset/task/1630/) · [Adapter source](../examples/judges/cses_tasks_and_deadlines.cpp)

### cses-teleporters-path

Semantic oracle and local fixtures. [Teleporters Path](https://cses.fi/problemset/task/1693/) · [Adapter source](../examples/judges/cses_teleporters_path.cpp)

### cses-third-permutation

Semantic oracle and local fixtures. [Third Permutation](https://cses.fi/problemset/task/3422/) · [Adapter source](../examples/judges/cses_third_permutation.cpp)

### cses-throwing-dice

Semantic oracle and local fixtures. [Throwing Dice](https://cses.fi/problemset/task/1096/) · [Adapter source](../examples/judges/cses_throwing_dice.cpp)

### cses-tournament-graph-distribution

Semantic oracle and local fixtures. [Tournament Graph Distribution](https://cses.fi/problemset/task/3232/) · [Adapter source](../examples/judges/cses_tournament_graph_distribution.cpp)

### cses-tower-of-hanoi

Semantic oracle and local fixtures. [Tower of Hanoi](https://cses.fi/problemset/task/2165/) · [Adapter source](../examples/judges/cses_tower_of_hanoi.cpp)

### cses-towers

Semantic oracle and local fixtures. [Towers](https://cses.fi/problemset/task/1073/) · [Adapter source](../examples/judges/cses_towers.cpp)

### cses-traffic-lights

Semantic oracle and local fixtures. [Traffic Lights](https://cses.fi/problemset/task/1163/) · [Adapter source](../examples/judges/cses_traffic_lights.cpp)

### cses-trailing-zeros

Semantic oracle and local fixtures. [Trailing Zeros](https://cses.fi/problemset/task/1618/) · [Adapter source](../examples/judges/cses_trailing_zeros.cpp)

### cses-transfer-speeds-sum

Semantic oracle and local fixtures. [Transfer Speeds Sum](https://cses.fi/problemset/task/3111/) · [Adapter source](../examples/judges/cses_transfer_speeds_sum.cpp)

### cses-tree-coin-collecting-i

Semantic oracle and local fixtures. [Tree Coin Collecting I](https://cses.fi/problemset/task/3114/) · [Adapter source](../examples/judges/cses_tree_coin_collecting_i.cpp)

### cses-tree-coin-collecting-ii

Semantic oracle and local fixtures. [Tree Coin Collecting II](https://cses.fi/problemset/task/3149/) · [Adapter source](../examples/judges/cses_tree_coin_collecting_ii.cpp)

### cses-tree-diameter

Semantic oracle and local fixtures. [Tree Diameter](https://cses.fi/problemset/task/1131/) · [Adapter source](../examples/judges/cses_tree_diameter.cpp)

### cses-tree-distances-i

Semantic oracle and local fixtures. [Tree Distances I](https://cses.fi/problemset/task/1132/) · [Adapter source](../examples/judges/cses_tree_distances_i.cpp)

### cses-tree-distances-ii

Semantic oracle and local fixtures. [Tree Distances II](https://cses.fi/problemset/task/1133/) · [Adapter source](../examples/judges/cses_tree_distances_ii.cpp)

### cses-tree-isomorphism-i

Semantic oracle and local fixtures. [Tree Isomorphism I](https://cses.fi/problemset/task/1700/) · [Adapter source](../examples/judges/cses_tree_isomorphism_i.cpp)

### cses-tree-isomorphism-ii

Semantic oracle and local fixtures. [Tree Isomorphism II](https://cses.fi/problemset/task/1701/) · [Adapter source](../examples/judges/cses_tree_isomorphism_ii.cpp)

### cses-tree-matching

Semantic oracle and local fixtures. [Tree Matching](https://cses.fi/problemset/task/1130/) · [Adapter source](../examples/judges/cses_tree_matching.cpp)

### cses-tree-traversals

Semantic oracle and local fixtures. [Tree Traversals](https://cses.fi/problemset/task/1702/) · [Adapter source](../examples/judges/cses_tree_traversals.cpp)

### cses-triangle-number-sums

Semantic oracle and local fixtures. [Triangle Number Sums](https://cses.fi/problemset/task/3406/) · [Adapter source](../examples/judges/cses_triangle_number_sums.cpp)

### cses-two-array-average

Semantic oracle and local fixtures. [Two Array Average](https://cses.fi/problemset/task/3361/) · [Adapter source](../examples/judges/cses_two_array_average.cpp)

### cses-two-knights

Semantic oracle and local fixtures. [Two Knights](https://cses.fi/problemset/task/1072/) · [Adapter source](../examples/judges/cses_two_knights.cpp)

### cses-two-sets

Semantic oracle and local fixtures. [Two Sets](https://cses.fi/problemset/task/1092/) · [Adapter source](../examples/judges/cses_two_sets.cpp)

### cses-two-sets-ii

Semantic oracle and local fixtures. [Two Sets II](https://cses.fi/problemset/task/1093/) · [Adapter source](../examples/judges/cses_two_sets_ii.cpp)

### cses-two-stacks-sorting

Semantic oracle and local fixtures. [Two Stacks Sorting](https://cses.fi/problemset/task/2402/) · [Adapter source](../examples/judges/cses_two_stacks_sorting.cpp)

### cses-visible-buildings-queries

Semantic oracle and local fixtures. [Visible Buildings Queries](https://cses.fi/problemset/task/3304/) · [Adapter source](../examples/judges/cses_visible_buildings_queries.cpp)

### cses-visiting-cities

Semantic oracle and local fixtures. [Visiting Cities](https://cses.fi/problemset/task/1203/) · [Adapter source](../examples/judges/cses_visiting_cities.cpp)

### cses-water-containers-moves

Semantic oracle and local fixtures. [Water Containers Moves](https://cses.fi/problemset/task/3213/) · [Adapter source](../examples/judges/cses_water_containers_moves.cpp)

### cses-water-containers-queries

Semantic oracle and local fixtures. [Water Containers Queries](https://cses.fi/problemset/task/3214/) · [Adapter source](../examples/judges/cses_water_containers_queries.cpp)

### cses-weird-algorithm

Semantic oracle and local fixtures. [Weird Algorithm](https://cses.fi/problemset/task/1068/) · [Adapter source](../examples/judges/cses_weird_algorithm.cpp)

### cses-word-combinations

Semantic oracle and local fixtures. [Word Combinations](https://cses.fi/problemset/task/1731/) · [Adapter source](../examples/judges/cses_word_combinations.cpp)

### cses-writing-numbers

Semantic oracle and local fixtures. [Writing Numbers](https://cses.fi/problemset/task/1086/) · [Adapter source](../examples/judges/cses_writing_numbers.cpp)

### cses-xor-pyramid-diagonal

Semantic oracle and local fixtures. [Xor Pyramid Diagonal](https://cses.fi/problemset/task/3194/) · [Adapter source](../examples/judges/cses_xor_pyramid_diagonal.cpp)

### cses-xor-pyramid-peak

Semantic oracle and local fixtures. [Xor Pyramid Peak](https://cses.fi/problemset/task/2419/) · [Adapter source](../examples/judges/cses_xor_pyramid_peak.cpp)

### cses-xor-pyramid-row

Semantic oracle and local fixtures. [Xor Pyramid Row](https://cses.fi/problemset/task/3195/) · [Adapter source](../examples/judges/cses_xor_pyramid_row.cpp)

### cut-and-paste

Semantic oracle and local fixtures. [CSES Cut and Paste](https://cses.fi/problemset/task/2072/) · [Adapter source](../examples/judges/cut_and_paste.cpp)

### cycle-detection

Upstream Library Checker and local fixtures. [Cycle Detection (Directed)](https://judge.yosupo.jp/problem/cycle_detection) · [Adapter source](../examples/library-checker/cycle_detection.cpp)

### cycle-detection-undirected

Upstream Library Checker and local fixtures. [Cycle Detection (Undirected)](https://judge.yosupo.jp/problem/cycle_detection_undirected) · [Adapter source](../examples/library-checker/cycle_detection_undirected.cpp)

### deque-operate-all-composite

Upstream Library Checker and local fixtures. [Deque Operate All Composite](https://judge.yosupo.jp/problem/deque_operate_all_composite) · [Adapter source](../examples/library-checker/deque_operate_all_composite.cpp)

### directedmst

Upstream Library Checker and local fixtures. [Directed Minimum Spanning Arborescence](https://judge.yosupo.jp/problem/directedmst) · [Adapter source](../examples/library-checker/directedmst.cpp)

### distinct-routes

Semantic oracle and local fixtures. [CSES Distinct Routes](https://cses.fi/problemset/task/1711/) · [Adapter source](../examples/judges/distinct_routes.cpp)

### division-of-polynomials

Upstream Library Checker and local fixtures. [Division of Polynomials](https://judge.yosupo.jp/problem/division_of_polynomials) · [Adapter source](../examples/library-checker/division_of_polynomials.cpp)

### dominatortree

Upstream Library Checker and local fixtures. [Dominator Tree](https://judge.yosupo.jp/problem/dominatortree) · [Adapter source](../examples/library-checker/dominatortree.cpp)

### download-speed

Semantic oracle and local fixtures. [CSES Download Speed](https://cses.fi/problemset/task/1694/) · [Adapter source](../examples/judges/download_speed.cpp)

### dynamic-lca

Semantic oracle and local fixtures. [SPOJ DYNALCA Dynamic LCA](https://www.spoj.com/problems/DYNALCA/) · [Adapter source](../examples/judges/dynamic_lca.cpp)

### dynamic-sequence-range-affine-range-sum

Upstream Library Checker and local fixtures. [Dynamic Sequence Range Affine Range Sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) · [Adapter source](../examples/library-checker/dynamic_sequence_range_affine_range_sum.cpp)

### dynamic-tree-vertex-add-path-sum

Upstream Library Checker and local fixtures. [Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) · [Adapter source](../examples/library-checker/dynamic_tree_vertex_add_path_sum.cpp)

### dynamic-tree-vertex-set-path-composite

Upstream Library Checker and local fixtures. [Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) · [Adapter source](../examples/library-checker/dynamic_tree_vertex_set_path_composite.cpp)

### eertree

Upstream Library Checker and local fixtures. [Eertree](https://judge.yosupo.jp/problem/eertree) · [Adapter source](../examples/library-checker/eertree.cpp)

### enumerate-palindromes

Upstream Library Checker and local fixtures. [Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) · [Adapter source](../examples/library-checker/enumerate_palindromes.cpp) · [Booklet adapter](../print/adapters/enumerate_palindromes.cpp)

### enumerate-primes

Upstream Library Checker and local fixtures. [Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) · [Adapter source](../examples/library-checker/enumerate_primes.cpp)

### enumerate-quotients

Upstream Library Checker and local fixtures. [Enumerate Quotients](https://judge.yosupo.jp/problem/enumerate_quotients) · [Adapter source](../examples/library-checker/enumerate_quotients.cpp)

### enumerate-triangles

Upstream Library Checker and local fixtures. [Enumerate Triangles](https://judge.yosupo.jp/problem/enumerate_triangles) · [Adapter source](../examples/library-checker/enumerate_triangles.cpp)

### euclidean-mst

Upstream Library Checker and local fixtures. [Euclidean MST](https://judge.yosupo.jp/problem/euclidean_mst) · [Adapter source](../examples/library-checker/euclidean_mst.cpp)

### eulerian-trail-directed

Upstream Library Checker and local fixtures. [Eulerian Trail (Directed)](https://judge.yosupo.jp/problem/eulerian_trail_directed) · [Adapter source](../examples/library-checker/eulerian_trail_directed.cpp)

### eulerian-trail-undirected

Upstream Library Checker and local fixtures. [Undirected Eulerian Trail](https://judge.yosupo.jp/problem/eulerian_trail_undirected) · [Adapter source](../examples/library-checker/eulerian_trail_undirected.cpp)

### exp-of-formal-power-series

Upstream Library Checker and local fixtures. [Exp of Formal Power Series](https://judge.yosupo.jp/problem/exp_of_formal_power_series) · [Adapter source](../examples/library-checker/exp_of_formal_power_series.cpp)

### exp-of-formal-power-series-sparse

Upstream Library Checker and local fixtures. [Exp of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/exp_of_formal_power_series_sparse) · [Adapter source](../examples/library-checker/exp_of_formal_power_series_sparse.cpp)

### exp-of-set-power-series

Upstream Library Checker and local fixtures. [Exp of Set Power Series](https://judge.yosupo.jp/problem/exp_of_set_power_series) · [Adapter source](../examples/library-checker/exp_of_set_power_series.cpp)

### fft-polynomial-product

Semantic oracle and local fixtures. [AtCoder ATC001 C](https://atcoder.jp/contests/atc001/tasks/fft_c) · [Adapter source](../examples/judges/fft_polynomial_product.cpp)

### find-linear-recurrence

Upstream Library Checker and local fixtures. [Find Linear Recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) · [Adapter source](../examples/library-checker/find_linear_recurrence.cpp)

### fixed-length-paths

Semantic oracle and local fixtures. [CSES Fixed-Length Paths I](https://cses.fi/problemset/task/2080/) · [Adapter source](../examples/judges/fixed_length_paths.cpp)

### frequency-table-of-tree-distance

Upstream Library Checker and local fixtures. [Frequency Table of Tree Distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) · [Adapter source](../examples/library-checker/frequency_table_of_tree_distance.cpp)

### furthest-pair

Upstream Library Checker and local fixtures. [Furthest Pair](https://judge.yosupo.jp/problem/furthest_pair) · [Adapter source](../examples/library-checker/furthest_pair.cpp)

### gcd-convolution

Upstream Library Checker and local fixtures. [Gcd Convolution](https://judge.yosupo.jp/problem/gcd_convolution) · [Adapter source](../examples/library-checker/gcd_convolution.cpp)

### general-matching

Upstream Library Checker and local fixtures. [Matching on General Graph](https://judge.yosupo.jp/problem/general_matching) · [Adapter source](../examples/library-checker/general_matching.cpp)

### general-weighted-matching

Upstream Library Checker and local fixtures. [General Weighted Matching](https://judge.yosupo.jp/problem/general_weighted_matching) · [Adapter source](../examples/library-checker/general_weighted_matching.cpp)

### gomory-hu-min-cut

Semantic oracle and local fixtures. [Luogu P4897 Gomory-Hu Tree](https://www.luogu.com.cn/problem/P4897) · [Adapter source](../examples/judges/gomory_hu_min_cut.cpp)

### heavy-snowfall

Semantic oracle and local fixtures. [IPSC 2016 Heavy Snowfall](https://ipsc.ksp.sk/2016/real/problems/h.html) · [Adapter source](../examples/judges/heavy_snowfall.cpp)

### incremental-minimum-spanning-forest

Upstream Library Checker and local fixtures. [Incremental Minimum Spanning Forest](https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest) · [Adapter source](../examples/library-checker/incremental_minimum_spanning_forest.cpp)

### intersection-of-f2-vector-spaces

Upstream Library Checker and local fixtures. [Intersection of F2 Vector Spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces) · [Adapter source](../examples/library-checker/intersection_of_f2_vector_spaces.cpp)

### inv-of-formal-power-series

Upstream Library Checker and local fixtures. [Inverse of Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series) · [Adapter source](../examples/library-checker/inv_of_formal_power_series.cpp)

### inv-of-formal-power-series-sparse

Upstream Library Checker and local fixtures. [Inv of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/inv_of_formal_power_series_sparse) · [Adapter source](../examples/library-checker/inv_of_formal_power_series_sparse.cpp)

### inverse-matrix

Upstream Library Checker and local fixtures. [Inverse Matrix](https://judge.yosupo.jp/problem/inverse_matrix) · [Adapter source](../examples/library-checker/inverse_matrix.cpp)

### inverse-matrix-mod-2

Upstream Library Checker and local fixtures. [Inverse Matrix (Mod 2)](https://judge.yosupo.jp/problem/inverse_matrix_mod_2) · [Adapter source](../examples/library-checker/inverse_matrix_mod_2.cpp)

### investigation

Semantic oracle and local fixtures. [CSES Investigation](https://cses.fi/problemset/task/1202/) · [Adapter source](../examples/judges/investigation.cpp)

### jump-on-tree

Upstream Library Checker and local fixtures. [Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) · [Adapter source](../examples/library-checker/jump_on_tree.cpp)

### kattis-shortestpath3

Semantic oracle and local fixtures. [Single source shortest path, negative weights](https://open.kattis.com/problems/shortestpath3) · [Adapter source](../examples/judges/kattis_shortestpath3.cpp)

### kattis-turbo

Semantic oracle and local fixtures. [Turbo](https://open.kattis.com/problems/turbo) · [Adapter source](../examples/judges/kattis_turbo.cpp)

### kth-root-integer

Upstream Library Checker and local fixtures. [Kth Root (Integer)](https://judge.yosupo.jp/problem/kth_root_integer) · [Adapter source](../examples/library-checker/kth_root_integer.cpp)

### kth-term-of-linearly-recurrent-sequence

Upstream Library Checker and local fixtures. [Kth Term of Linearly Recurrent Sequence](https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence) · [Adapter source](../examples/library-checker/kth_term_of_linearly_recurrent_sequence.cpp)

### lca

Upstream Library Checker and local fixtures. [Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) · [Adapter source](../examples/library-checker/lca.cpp) · [Booklet adapter](../print/adapters/lca.cpp)

### lcm-convolution

Upstream Library Checker and local fixtures. [Lcm Convolution](https://judge.yosupo.jp/problem/lcm_convolution) · [Adapter source](../examples/library-checker/lcm_convolution.cpp)

### line-add-get-min

Upstream Library Checker and local fixtures. [Line Add Get Min](https://judge.yosupo.jp/problem/line_add_get_min) · [Adapter source](../examples/library-checker/line_add_get_min.cpp)

### log-of-formal-power-series

Upstream Library Checker and local fixtures. [Log of Formal Power Series](https://judge.yosupo.jp/problem/log_of_formal_power_series) · [Adapter source](../examples/library-checker/log_of_formal_power_series.cpp)

### log-of-formal-power-series-sparse

Upstream Library Checker and local fixtures. [Log of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/log_of_formal_power_series_sparse) · [Adapter source](../examples/library-checker/log_of_formal_power_series_sparse.cpp)

### log-of-set-power-series

Upstream Library Checker and local fixtures. [Log of Set Power Series](https://judge.yosupo.jp/problem/log_of_set_power_series) · [Adapter source](../examples/library-checker/log_of_set_power_series.cpp)

### longest-common-subsequence

Published judge data and local fixtures. [AOJ Longest Common Subsequence](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_10_C) · [Adapter source](../examples/judges/longest_common_subsequence.cpp)

### longest-common-substring

Upstream Library Checker and local fixtures. [Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) · [Adapter source](../examples/library-checker/longest_common_substring.cpp)

### longest-increasing-subsequence

Upstream Library Checker and local fixtures. [Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) · [Adapter source](../examples/library-checker/longest_increasing_subsequence.cpp)

### luogu-difference-constraints

Semantic oracle and local fixtures. [Luogu Difference Constraints](https://www.luogu.com.cn/problem/P5960) · [Adapter source](../examples/judges/luogu_difference_constraints.cpp)

### lyndon-factorization

Upstream Library Checker and local fixtures. [Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization) · [Adapter source](../examples/library-checker/lyndon_factorization.cpp)

### manhattanmst

Upstream Library Checker and local fixtures. [Manhattan MST](https://judge.yosupo.jp/problem/manhattanmst) · [Adapter source](../examples/library-checker/manhattanmst.cpp)

### matrix-det

Upstream Library Checker and local fixtures. [Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) · [Adapter source](../examples/library-checker/matrix_det.cpp)

### matrix-det-arbitrary-mod

Upstream Library Checker and local fixtures. [Determinant of Matrix (Arbitrary Mod)](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod) · [Adapter source](../examples/library-checker/matrix_det_arbitrary_mod.cpp)

### matrix-det-mod-2

Upstream Library Checker and local fixtures. [Determinant of Matrix (Mod 2)](https://judge.yosupo.jp/problem/matrix_det_mod_2) · [Adapter source](../examples/library-checker/matrix_det_mod_2.cpp)

### matrix-product

Upstream Library Checker and local fixtures. [Matrix Product](https://judge.yosupo.jp/problem/matrix_product) · [Adapter source](../examples/library-checker/matrix_product.cpp)

### matrix-product-mod-2

Upstream Library Checker and local fixtures. [Matrix Product (Mod 2)](https://judge.yosupo.jp/problem/matrix_product_mod_2) · [Adapter source](../examples/library-checker/matrix_product_mod_2.cpp)

### matrix-rank

Upstream Library Checker and local fixtures. [Rank of Matrix](https://judge.yosupo.jp/problem/matrix_rank) · [Adapter source](../examples/library-checker/matrix_rank.cpp)

### matrix-rank-mod-2

Upstream Library Checker and local fixtures. [Rank of Matrix (Mod 2)](https://judge.yosupo.jp/problem/matrix_rank_mod_2) · [Adapter source](../examples/library-checker/matrix_rank_mod_2.cpp)

### message-route

Semantic oracle and local fixtures. [CSES Message Route](https://cses.fi/problemset/task/1667/) · [Adapter source](../examples/judges/message_route.cpp)

### min-cost-b-flow

Upstream Library Checker and local fixtures. [Minimum Cost b-flow](https://judge.yosupo.jp/problem/min_cost_b_flow) · [Adapter source](../examples/library-checker/min_cost_b_flow.cpp)

### min-plus-convolution-convex-arbitrary

Upstream Library Checker and local fixtures. [Min Plus Convolution (Convex and Arbitrary)](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) · [Adapter source](../examples/library-checker/min_plus_convolution_convex_arbitrary.cpp)

### min-plus-convolution-convex-convex

Upstream Library Checker and local fixtures. [Min Plus Convolution (Convex and Convex)](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex) · [Adapter source](../examples/library-checker/min_plus_convolution_convex_convex.cpp)

### minimum-enclosing-circle

Upstream Library Checker and local fixtures. [Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) · [Adapter source](../examples/library-checker/minimum_enclosing_circle.cpp)

### minimum-spanning-tree

Upstream Library Checker and local fixtures. [Minimum Spanning Tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) · [Adapter source](../examples/library-checker/minimum_spanning_tree.cpp)

### montmort-number-mod

Upstream Library Checker and local fixtures. [Montmort Number](https://judge.yosupo.jp/problem/montmort_number_mod) · [Adapter source](../examples/library-checker/montmort_number_mod.cpp)

### multipoint-evaluation

Upstream Library Checker and local fixtures. [Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation) · [Adapter source](../examples/library-checker/multipoint_evaluation.cpp)

### multipoint-evaluation-on-geometric-sequence

Upstream Library Checker and local fixtures. [Multipoint Evaluation (Geometric Sequence)](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence) · [Adapter source](../examples/library-checker/multipoint_evaluation_on_geometric_sequence.cpp)

### number-of-subsequences

Upstream Library Checker and local fixtures. [Number of Subsequences](https://judge.yosupo.jp/problem/number_of_subsequences) · [Adapter source](../examples/library-checker/number_of_subsequences.cpp)

### number-of-substrings

Upstream Library Checker and local fixtures. [Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) · [Adapter source](../examples/library-checker/number_of_substrings.cpp) · [Booklet adapter](../print/adapters/number_of_substrings.cpp)

### omnicircumnavigation

Published judge data and local fixtures. [Omnicircumnavigation](https://github.com/google/coding-competitions-archive/tree/main/codejam/2017/world_finals/omnicircumnavigation) · [Adapter source](../examples/judges/omnicircumnavigation.cpp)

### ordered-set

Upstream Library Checker and local fixtures. [Ordered Set](https://judge.yosupo.jp/problem/ordered_set) · [Adapter source](../examples/library-checker/ordered_set.cpp)

### partition-function

Upstream Library Checker and local fixtures. [Partition Function](https://judge.yosupo.jp/problem/partition_function) · [Adapter source](../examples/library-checker/partition_function.cpp)

### persistent-queue

Upstream Library Checker and local fixtures. [Persistent Queue](https://judge.yosupo.jp/problem/persistent_queue) · [Adapter source](../examples/library-checker/persistent_queue.cpp)

### persistent-range-affine-range-sum

Upstream Library Checker and local fixtures. [Persistent Range Affine Range Sum](https://judge.yosupo.jp/problem/persistent_range_affine_range_sum) · [Adapter source](../examples/library-checker/persistent_range_affine_range_sum.cpp)

### persistent-unionfind

Upstream Library Checker and local fixtures. [Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) · [Adapter source](../examples/library-checker/persistent_unionfind.cpp)

### point-add-range-sum

Upstream Library Checker and local fixtures. [Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) · [Adapter source](../examples/library-checker/point_add_range_sum.cpp) · [Booklet adapter](../print/adapters/point_add_range_sum.cpp)

### point-add-rectangle-sum

Upstream Library Checker and local fixtures. [Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) · [Adapter source](../examples/library-checker/point_add_rectangle_sum.cpp)

### point-set-range-composite

Upstream Library Checker and local fixtures. [Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) · [Adapter source](../examples/library-checker/point_set_range_composite.cpp)

### point-set-range-composite-large-array

Upstream Library Checker and local fixtures. [Point Set Range Composite (Large Array)](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) · [Adapter source](../examples/library-checker/point_set_range_composite_large_array.cpp)

### point-set-range-frequency

Upstream Library Checker and local fixtures. [Point Set Range Frequency](https://judge.yosupo.jp/problem/point_set_range_frequency) · [Adapter source](../examples/library-checker/point_set_range_frequency.cpp)

### point-set-tree-path-composite-sum-fixed-root

Upstream Library Checker and local fixtures. [Point Set Tree Path Composite Sum (Fixed Root)](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) · [Adapter source](../examples/library-checker/point_set_tree_path_composite_sum_fixed_root.cpp)

### police-chase

Semantic oracle and local fixtures. [CSES Police Chase](https://cses.fi/problemset/task/1695/) · [Adapter source](../examples/judges/police_chase.cpp)

### polycut-total-volume

Published judge data and local fixtures. [Polycut (total volume across pieces)](https://qoj.ac/problem/9704) · [Adapter source](../examples/judges/polycut_total_volume.cpp)

### polynomial-interpolation

Upstream Library Checker and local fixtures. [Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) · [Adapter source](../examples/library-checker/polynomial_interpolation.cpp)

### polynomial-interpolation-on-geometric-sequence

Upstream Library Checker and local fixtures. [Polynomial Interpolation (Geometric Sequence)](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence) · [Adapter source](../examples/library-checker/polynomial_interpolation_on_geometric_sequence.cpp)

### polynomial-queries

Semantic oracle and local fixtures. [CSES Polynomial Queries](https://cses.fi/problemset/task/1736/) · [Adapter source](../examples/judges/polynomial_queries.cpp)

### polynomial-taylor-shift

Upstream Library Checker and local fixtures. [Polynomial Taylor Shift](https://judge.yosupo.jp/problem/polynomial_taylor_shift) · [Adapter source](../examples/library-checker/polynomial_taylor_shift.cpp)

### pow-of-formal-power-series

Upstream Library Checker and local fixtures. [Pow of Formal Power Series](https://judge.yosupo.jp/problem/pow_of_formal_power_series) · [Adapter source](../examples/library-checker/pow_of_formal_power_series.cpp)

### pow-of-formal-power-series-sparse

Upstream Library Checker and local fixtures. [Pow of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/pow_of_formal_power_series_sparse) · [Adapter source](../examples/library-checker/pow_of_formal_power_series_sparse.cpp)

### pow-of-matrix

Upstream Library Checker and local fixtures. [Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix) · [Adapter source](../examples/library-checker/pow_of_matrix.cpp)

### predecessor-problem

Upstream Library Checker and local fixtures. [Predecessor Problem](https://judge.yosupo.jp/problem/predecessor_problem) · [Adapter source](../examples/library-checker/predecessor_problem.cpp)

### prefix-sum-of-binomial-coefficient

Upstream Library Checker and local fixtures. [Prefix Sum of Binomial Coefficient](https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient) · [Adapter source](../examples/library-checker/prefix_sum_of_binomial_coefficient.cpp)

### prefix-sum-of-polynomial

Upstream Library Checker and local fixtures. [Prefix Sum of Polynomial](https://judge.yosupo.jp/problem/prefix_sum_of_polynomial) · [Adapter source](../examples/library-checker/prefix_sum_of_polynomial.cpp)

### product-of-polynomial-sequence

Upstream Library Checker and local fixtures. [Product of Polynomial Sequence](https://judge.yosupo.jp/problem/product_of_polynomial_sequence) · [Adapter source](../examples/library-checker/product_of_polynomial_sequence.cpp)

### queue-operate-all-composite

Upstream Library Checker and local fixtures. [Queue Operate All Composite](https://judge.yosupo.jp/problem/queue_operate_all_composite) · [Adapter source](../examples/library-checker/queue_operate_all_composite.cpp)

### range-add-range-min

Upstream Library Checker and local fixtures. [Range Add Range Min](https://judge.yosupo.jp/problem/range_add_range_min) · [Adapter source](../examples/library-checker/range_add_range_min.cpp)

### range-add-range-sum

Semantic oracle, published judge data, and local fixtures. [AOJ Range Add Query](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_G) · [Adapter source](../examples/judges/range_add_range_sum.cpp)

### range-affine-point-get

Upstream Library Checker and local fixtures. [Range Affine Point Get](https://judge.yosupo.jp/problem/range_affine_point_get) · [Adapter source](../examples/library-checker/range_affine_point_get.cpp)

### range-affine-range-sum

Upstream Library Checker and local fixtures. [Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) · [Adapter source](../examples/library-checker/range_affine_range_sum.cpp)

### range-affine-range-sum-large-array

Upstream Library Checker and local fixtures. [Range Affine Range Sum (Large Array)](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array) · [Adapter source](../examples/library-checker/range_affine_range_sum_large_array.cpp)

### range-chmin-chmax-add-range-sum

Upstream Library Checker and local fixtures. [Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) · [Adapter source](../examples/library-checker/range_chmin_chmax_add_range_sum.cpp)

### range-kth-smallest

Upstream Library Checker and local fixtures. [Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) · [Adapter source](../examples/library-checker/range_kth_smallest.cpp)

### range-parallel-unionfind

Upstream Library Checker and local fixtures. [Range Parallel Unionfind](https://judge.yosupo.jp/problem/range_parallel_unionfind) · [Adapter source](../examples/library-checker/range_parallel_unionfind.cpp)

### range-reverse-range-sum

Upstream Library Checker and local fixtures. [Range Reverse Range Sum](https://judge.yosupo.jp/problem/range_reverse_range_sum) · [Adapter source](../examples/library-checker/range_reverse_range_sum.cpp)

### range-set-range-composite

Upstream Library Checker and local fixtures. [Range Set Range Composite](https://judge.yosupo.jp/problem/range_set_range_composite) · [Adapter source](../examples/library-checker/range_set_range_composite.cpp)

### rectangle-add-point-get

Upstream Library Checker and local fixtures. [Rectangle Add Point Get](https://judge.yosupo.jp/problem/rectangle_add_point_get) · [Adapter source](../examples/library-checker/rectangle_add_point_get.cpp)

### rectangle-sum

Upstream Library Checker and local fixtures. [Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) · [Adapter source](../examples/library-checker/rectangle_sum.cpp)

### road-reparation

Semantic oracle and local fixtures. [CSES Road Reparation](https://cses.fi/problemset/task/1675/) · [Adapter source](../examples/judges/road_reparation.cpp)

### road-times

Published judge data and local fixtures. [Road Times](https://icpcarchive.github.io/ICPC-World-Finals/2016-ICPC-World-Finals/problems/I.html) · [Adapter source](../examples/judges/road_times.cpp)

### robotic-sort

Semantic oracle and local fixtures. [SPOJ CERC07S Robotic Sort](https://www.spoj.com/problems/CERC07S/) · [Adapter source](../examples/judges/robotic_sort.cpp)

### rooted-tree-isomorphism-classification

Upstream Library Checker and local fixtures. [Rooted Tree Isomorphism Classification](https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification) · [Adapter source](../examples/library-checker/rooted_tree_isomorphism_classification.cpp)

### scc

Upstream Library Checker and local fixtures. [Strongly Connected Components](https://judge.yosupo.jp/problem/scc) · [Adapter source](../examples/library-checker/scc.cpp)

### segment-add-get-min

Upstream Library Checker and local fixtures. [Segment Add Get Min](https://judge.yosupo.jp/problem/segment_add_get_min) · [Adapter source](../examples/library-checker/segment_add_get_min.cpp)

### set-xor-min

Upstream Library Checker and local fixtures. [Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min) · [Adapter source](../examples/library-checker/set_xor_min.cpp)

### sharp-p-subset-sum

Upstream Library Checker and local fixtures. [Subset Sum Counting](https://judge.yosupo.jp/problem/sharp_p_subset_sum) · [Adapter source](../examples/library-checker/sharp_p_subset_sum.cpp)

### shift-of-sampling-points-of-polynomial

Upstream Library Checker and local fixtures. [Shift of Sampling Points of Polynomial](https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial) · [Adapter source](../examples/library-checker/shift_of_sampling_points_of_polynomial.cpp)

### shortest-path

Upstream Library Checker and local fixtures. [Shortest Path](https://judge.yosupo.jp/problem/shortest_path) · [Adapter source](../examples/library-checker/shortest_path.cpp) · [Booklet adapter](../print/adapters/shortest_path.cpp)

### shortest-path-negative-edges

Published judge data and local fixtures. [AOJ Single Source Shortest Path (Negative Edges)](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_B) · [Adapter source](../examples/judges/shortest_path_negative_edges.cpp)

### sort-points-by-argument

Upstream Library Checker and local fixtures. [Sort Points by Argument](https://judge.yosupo.jp/problem/sort_points_by_argument) · [Adapter source](../examples/library-checker/sort_points_by_argument.cpp)

### sqrt-of-formal-power-series

Upstream Library Checker and local fixtures. [Sqrt of Formal Power Series](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) · [Adapter source](../examples/library-checker/sqrt_of_formal_power_series.cpp)

### sqrt-of-formal-power-series-sparse

Upstream Library Checker and local fixtures. [Sqrt of Formal Power Series (Sparse)](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series_sparse) · [Adapter source](../examples/library-checker/sqrt_of_formal_power_series_sparse.cpp)

### static-convex-hull

Upstream Library Checker and local fixtures. [Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull) · [Adapter source](../examples/library-checker/static_convex_hull.cpp)

### static-range-count-distinct

Upstream Library Checker and local fixtures. [Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) · [Adapter source](../examples/library-checker/static_range_count_distinct.cpp)

### static-range-frequency

Upstream Library Checker and local fixtures. [Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) · [Adapter source](../examples/library-checker/static_range_frequency.cpp)

### static-range-inversions-query

Upstream Library Checker and local fixtures. [Static Range Inversions Query](https://judge.yosupo.jp/problem/static_range_inversions_query) · [Adapter source](../examples/library-checker/static_range_inversions_query.cpp)

### static-range-mode-query

Upstream Library Checker and local fixtures. [Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query) · [Adapter source](../examples/library-checker/static_range_mode_query.cpp)

### static-range-sum

Upstream Library Checker and local fixtures. [Static Range Sum](https://judge.yosupo.jp/problem/static_range_sum) · [Adapter source](../examples/library-checker/static_range_sum.cpp)

### static-range-sum-with-upper-bound

Upstream Library Checker and local fixtures. [Static Range Sum with Upper Bound](https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound) · [Adapter source](../examples/library-checker/static_range_sum_with_upper_bound.cpp)

### static-rectangle-add-rectangle-sum

Upstream Library Checker and local fixtures. [Static Rectangle Add Rectangle Sum](https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum) · [Adapter source](../examples/library-checker/static_rectangle_add_rectangle_sum.cpp)

### staticrmq

Upstream Library Checker and local fixtures. [Static RMQ](https://judge.yosupo.jp/problem/staticrmq) · [Adapter source](../examples/library-checker/staticrmq.cpp) · [Booklet adapter](../print/adapters/staticrmq.cpp)

### stirling-number-of-the-first-kind

Upstream Library Checker and local fixtures. [Stirling Number of the First Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind) · [Adapter source](../examples/library-checker/stirling_number_of_the_first_kind.cpp)

### stirling-number-of-the-first-kind-fixed-k

Upstream Library Checker and local fixtures. [Stirling Number of the First Kind (Fixed K)](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_fixed_k) · [Adapter source](../examples/library-checker/stirling_number_of_the_first_kind_fixed_k.cpp)

### stirling-number-of-the-second-kind

Upstream Library Checker and local fixtures. [Stirling Number of the Second Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) · [Adapter source](../examples/library-checker/stirling_number_of_the_second_kind.cpp)

### stirling-number-of-the-second-kind-fixed-k

Upstream Library Checker and local fixtures. [Stirling Number of the Second Kind (Fixed K)](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k) · [Adapter source](../examples/library-checker/stirling_number_of_the_second_kind_fixed_k.cpp)

### string-matching

Semantic oracle and local fixtures. [CSES String Matching](https://cses.fi/problemset/task/1753/) · [Adapter source](../examples/judges/string_matching.cpp)

### subset-convolution

Upstream Library Checker and local fixtures. [Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution) · [Adapter source](../examples/library-checker/subset_convolution.cpp)

### suffixarray

Upstream Library Checker and local fixtures. [Suffix Array](https://judge.yosupo.jp/problem/suffixarray) · [Adapter source](../examples/library-checker/suffixarray.cpp) · [Booklet adapter](../print/adapters/suffixarray.cpp)

### sum-of-totient-function

Upstream Library Checker and local fixtures. [Sum of Totient Function](https://judge.yosupo.jp/problem/sum_of_totient_function) · [Adapter source](../examples/library-checker/sum_of_totient_function.cpp)

### system-of-linear-equations

Upstream Library Checker and local fixtures. [System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) · [Adapter source](../examples/library-checker/system_of_linear_equations.cpp)

### system-of-linear-equations-mod-2

Upstream Library Checker and local fixtures. [System of Linear Equations (Mod 2)](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) · [Adapter source](../examples/library-checker/system_of_linear_equations_mod_2.cpp)

### timus-palindromes

Semantic oracle and local fixtures. [Timus 1960 Palindromes and Super Abilities](https://acm.timus.ru/problem.aspx?num=1960&space=1) · [Adapter source](../examples/judges/timus_palindromes.cpp)

### tree-diameter

Upstream Library Checker and local fixtures. [Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter) · [Adapter source](../examples/library-checker/tree_diameter.cpp)

### tree-path-affine-sum

Semantic oracle and local fixtures. [Luogu P1501 Tree II](https://www.luogu.com.cn/problem/P1501) · [Adapter source](../examples/judges/tree_path_affine_sum.cpp)

### tree-path-composite-sum

Upstream Library Checker and local fixtures. [Tree Path Composite Sum](https://judge.yosupo.jp/problem/tree_path_composite_sum) · [Adapter source](../examples/library-checker/tree_path_composite_sum.cpp)

### two-edge-connected-components

Upstream Library Checker and local fixtures. [Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components) · [Adapter source](../examples/library-checker/two_edge_connected_components.cpp)

### two-sat

Upstream Library Checker and local fixtures. [2-SAT](https://judge.yosupo.jp/problem/two_sat) · [Adapter source](../examples/library-checker/two_sat.cpp) · [Booklet adapter](../print/adapters/two_sat.cpp)

### unionfind

Upstream Library Checker and local fixtures. [Unionfind](https://judge.yosupo.jp/problem/unionfind) · [Adapter source](../examples/library-checker/unionfind.cpp)

### unionfind-with-potential

Upstream Library Checker and local fixtures. [Unionfind with Potential](https://judge.yosupo.jp/problem/unionfind_with_potential) · [Adapter source](../examples/library-checker/unionfind_with_potential.cpp)

### unionfind-with-potential-non-commutative-group

Upstream Library Checker and local fixtures. [Unionfind with Potential (Non-Commutative Group)](https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group) · [Adapter source](../examples/library-checker/unionfind_with_potential_non_commutative_group.cpp)

### vertex-add-path-sum

Upstream Library Checker and local fixtures. [Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) · [Adapter source](../examples/library-checker/vertex_add_path_sum.cpp)

### vertex-add-range-contour-sum-on-tree

Upstream Library Checker and local fixtures. [Vertex Add Range Contour Sum on Tree](https://judge.yosupo.jp/problem/vertex_add_range_contour_sum_on_tree) · [Adapter source](../examples/library-checker/vertex_add_range_contour_sum_on_tree.cpp)

### vertex-add-subtree-sum

Upstream Library Checker and local fixtures. [Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) · [Adapter source](../examples/library-checker/vertex_add_subtree_sum.cpp) · [Booklet adapter](../print/adapters/vertex_add_subtree_sum.cpp)

### vertex-set-path-composite

Upstream Library Checker and local fixtures. [Vertex Set Path Composite](https://judge.yosupo.jp/problem/vertex_set_path_composite) · [Adapter source](../examples/library-checker/vertex_set_path_composite.cpp)

### wildcard-pattern-matching

Upstream Library Checker and local fixtures. [Wildcard Pattern Matching](https://judge.yosupo.jp/problem/wildcard_pattern_matching) · [Adapter source](../examples/library-checker/wildcard_pattern_matching.cpp)

### zalgorithm

Upstream Library Checker and local fixtures. [Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) · [Adapter source](../examples/library-checker/zalgorithm.cpp)

## Maintaining the matrix

Update [the catalog](../tests/catalog.json) when adding a header, a regression, or a submission. Regenerate this page with `python3 tools/catalog.py render > docs/verification.md` and run `tests/run.sh`.
