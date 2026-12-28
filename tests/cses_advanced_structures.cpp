// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <vector>

#include "graphs/blocked_reachability.hpp"
#include "graphs/connection_history.hpp"
#include "introductory/exhaustive_search.hpp"
#include "numerical-algorithms/modular_convolution.hpp"
#include "numerical-algorithms/packed_counts.hpp"

void test_packed_counts() {
    assert(cp::population_count_32(0xffffffffu) == 32);
    assert(cp::population_count_64(0xfeed00000000000fULL) == 17);
    assert(cp::minimum_packed_hamming_distance({7, 9, 7}) == 0);
    assert(cp::minimum_packed_hamming_distance({0, 0x3fffffffu}) == 30);
    assert(cp::count_one_corner_rectangles({"111", "111", "011"}) == 5);
    assert(cp::count_one_corner_rectangles({""}) == 0);
    const auto same = cp::same_letter_corner_rectangles({"ABA", "BBZ", "ABA"});
    assert(same[0] && !same[1] && !same[25]);
    const auto pigeonhole = cp::same_letter_corner_rectangles({"AAA", "AAA", "AAA"});
    assert(pigeonhole[0]);
}

void test_blocked_reachability() {
    assert((cp::dag_reachable_vertex_counts({{}, {0}, {0, 1}, {1}}) == std::vector<std::size_t>{1, 2, 3, 3}));
    const cp::AdjacencyList cyclic{{1}, {2}, {0, 3}, {}, {}};
    assert((cp::directed_reachability_queries(cyclic, {{0, 3}, {3, 0}, {0, 2}, {4, 4}, {4, 1}}) ==
            std::vector<bool>{true, false, true, true, false}));
    cp::AdjacencyList chain(2051);
    for (std::size_t i = 1; i < chain.size(); ++i) chain[i - 1].push_back(i);
    const auto counts = cp::dag_reachable_vertex_counts(chain);
    for (std::size_t i = 0; i < counts.size(); ++i) assert(counts[i] == counts.size() - i);
    assert((cp::directed_reachability_queries(chain, {{1023, 1024}, {1024, 1023}, {0, 2050}, {2050, 2050}}) ==
            std::vector<bool>{true, false, true, true}));
}

void test_connection_history() {
    const cp::ConnectionHistory history(6, {{0, 1}, {1, 0}, {2, 2}, {2, 3}, {1, 3}, {3, 4}});
    assert(history.first_connection(0, 0) == 0);
    assert(history.first_connection(0, 1) == 1);
    assert(history.first_connection(2, 3) == 4);
    assert(history.first_connection(0, 2) == 5);
    assert(history.first_connection(4, 0) == 6);
    assert(!history.first_connection(4, 5));
}

void test_subset_target_counts() {
    assert(cp::count_subsets_with_sum({}, 0) == 1);
    assert(cp::count_subsets_with_sum({-2, 2, 0}, 0) == 4);
    assert(cp::count_subsets_with_sum({2, 2, 2, 2}, 4) == 6);
    assert(cp::count_subsets_with_sum(std::vector<std::int64_t>(40, 1), 20) == 137'846'528'820ULL);
}

void test_bounded_exact_convolution() {
    assert(cp::convolve_bounded_nonnegative({}, {1}).empty());
    assert((cp::convolve_bounded_nonnegative({1, 2}, {3, 4}) == std::vector<std::uint64_t>{3, 10, 8}));
    const std::vector<std::uint32_t> words(27, 100'000);
    const auto values = cp::convolve_bounded_nonnegative(words, words);
    for (std::size_t i = 0; i < values.size(); ++i) {
        const auto overlaps = i < 27 ? i + 1 : 53 - i;
        assert(values[i] == 10'000'000'000ULL * overlaps);
    }
    assert(cp::convolve_bounded_nonnegative({998'244'353u}, {469'762'048u})[0] ==
           998'244'353ULL * 469'762'048ULL);
}

int main() {
    test_packed_counts();
    test_blocked_reachability();
    test_connection_history();
    test_subset_target_counts();
    test_bounded_exact_convolution();
}
