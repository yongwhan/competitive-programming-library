// SPDX-License-Identifier: MIT
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

#include "mathematics/divisibility_counts.hpp"
#include "mathematics/exact_decimal_ratio.hpp"
#include "mathematics/fixed_walk_cost.hpp"
#include "mathematics/four_squares.hpp"
#include "mathematics/impartial_games.hpp"
#include "mathematics/permutation_index.hpp"
#include "mathematics/random_walk_occupancy.hpp"

void test_divisibility_counts() {
    assert(cp::greatest_shared_divisor({0, 2}) == 1);
    assert(cp::greatest_shared_divisor({0, 0, 1}) == 0);
    assert(cp::count_prime_multiples(20, {5, 2, 3}) == 14);
    assert(cp::count_prime_multiples(0, {2, 3}) == 0);
    for (int n = 0; n < 54; ++n) {
        int total = 0;
        for (int x = 1; x <= n; ++x) {
            for (int d = 1; d <= x; ++d) {
                if (x % d == 0) total += d;
            }
        }
        assert(cp::summatory_divisors_mod(n, 37) == total % 37);
    }
}

void test_divisibility_convolution() {
    using Op = cp::DivisibilityConvolution;
    assert(cp::divisibility_convolution({}, {}, Op::Lcm).empty());
    assert((cp::divisibility_convolution({3}, {4}, Op::Gcd) == std::vector<std::uint32_t>{0}));
    constexpr std::uint32_t mod = 17;
    std::mt19937 generator(44391);
    for (std::size_t n = 1; n <= 64; ++n) {
        std::vector<std::uint32_t> a(n + 1), b(n + 1), gcd(n + 1), lcm(n + 1);
        for (auto& value : a) value = static_cast<std::uint32_t>(generator());
        for (auto& value : b) value = static_cast<std::uint32_t>(generator());
        for (std::size_t i = 1; i <= n; ++i) {
            for (std::size_t j = 1; j <= n; ++j) {
                const auto product = std::uint64_t{a[i]} * b[j] % mod;
                const auto d = std::gcd(i, j);
                const auto m = std::lcm(i, j);
                gcd[d] = (gcd[d] + product) % mod;
                if (m <= n) lcm[m] = (lcm[m] + product) % mod;
            }
        }
        assert(cp::divisibility_convolution<mod>(a, b, Op::Gcd) == gcd);
        assert(cp::divisibility_convolution<mod>(a, b, Op::Lcm) == lcm);
    }
}

void test_exact_decimal_ratio() {
    using Count = cp::DecimalCount<4>;
    assert(cp::ratio_decimal_six(Count(1), Count(128), 1) == "0.007812");
    assert(cp::ratio_decimal_six(Count(3), Count(128), 1) == "0.023438");
    assert(cp::ratio_decimal_six(Count(1'999'999), Count(2'000'000), 1) == "1.000000");
    assert(cp::ratio_decimal_six(Count(0), Count(10), 0) == "0.000000");
    Count denominator(4'000'000'000U);
    Count numerator = denominator;
    numerator *= 7'000'000'000ULL;
    numerator /= 7;
    numerator += denominator;
    numerator -= denominator;
    denominator *= 1'000'000'000;
    assert(cp::ratio_decimal_six(numerator, denominator, 1) == "1.000000");
}

void test_fixed_walk_cost() {
    constexpr auto unreachable = cp::fixed_walk_inf;
    const cp::WalkCostMatrix graph{{unreachable, 2, 7}, {unreachable, unreachable, 1},
                                   {3, unreachable, unreachable}};
    assert((cp::fixed_walk_costs(graph, 0, 0) == std::vector<std::int64_t>{0, unreachable, unreachable}));
    assert(cp::fixed_walk_costs(graph, 0, 1)[2] == 7);
    assert(cp::fixed_walk_costs(graph, 0, 2)[2] == 3);
    assert(cp::fixed_walk_costs(graph, 0, 3)[0] == 6);
}

void test_four_squares() {
    const cp::FourSquares squares;
    const auto check = [&squares](int n) {
        int sum = 0;
        for (int x : squares.decompose(n)) {
            assert(x >= 0);
            sum += x * x;
        }
        assert(sum == n);
    };
    for (int n = 0; n <= 5000; ++n) check(n);
    for (int n = 9'999'000; n <= 10'000'000; ++n) check(n);
}

void test_impartial_games() {
    assert(cp::nim_value({2, 4, 6}, 6) == 0);
    assert(cp::nim_value({2, 4, 6}, 3) == 0);
    assert(cp::stair_game_value({1, 7, 2, 7, 3}) == 0);
    assert(cp::subset_decrement_wins({2, 7}));
    assert(!cp::subset_decrement_wins({2, 4}));
    assert((cp::subtraction_winners(6, {3, 1}) == std::vector<bool>{0, 1, 0, 1, 0, 1, 0}));
    assert((cp::unequal_split_grundy(7) == std::vector<int>{0, 0, 0, 1, 0, 2, 1, 0}));
}

void test_permutation_index() {
    const std::vector<int> order{2, 4, 5, 3, 1};
    assert(cp::permutation_from_rank(5, 42) == order);
    assert(cp::permutation_rank(order) == 42);
    assert(cp::permutation_rank({}) == 1 && cp::permutation_from_rank(0, 1).empty());
    const std::vector<int> last{2, 4, 1, 5, 3};
    for (int k = 1; k <= 5; ++k) assert(cp::josephus_step_two(5, k) == last[k - 1]);
    assert(cp::derangement_count_mod(0, 7) == 1);
    assert(cp::derangement_count_mod(5, 7) == 2);
}

void test_random_walk_occupancy() {
    const std::vector<std::vector<int>> path{{1}, {0, 2}, {1}};
    assert(cp::expected_empty_after_walks(path, 0) == 0);
    assert(cp::expected_empty_after_walks(path, 1) == 1);
    const std::vector<std::vector<int>> ring{{1, 2}, {0, 2}, {0, 1}};
    assert(std::abs(cp::expected_empty_after_walks(ring, 1) - 0.75L) < 1e-15L);
}

int main() {
    test_divisibility_counts();
    test_divisibility_convolution();
    test_exact_decimal_ratio();
    test_fixed_walk_cost();
    test_four_squares();
    test_impartial_games();
    test_permutation_index();
    test_random_walk_occupancy();
}
