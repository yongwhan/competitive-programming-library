// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "dynamic-programming/edit_distance.hpp"
#include "dynamic-programming/hamiltonian_paths.hpp"
#include "dynamic-programming/knapsack.hpp"
#include "geometry/closest_pair.hpp"
#include "geometry/closest_points.hpp"
#include "geometry/polygon.hpp"
#include "geometry/segment_intersection.hpp"
#include "mathematics/prime_binomial.hpp"
#include "mathematics/prime_sieve.hpp"

namespace {

void test_segment_intersection() {
    assert(cp::segments_intersect({0, 0}, {3, 0}, {6, 0}, {1, 0}));
    assert(!cp::segments_intersect({0, 0}, {3, 0}, {6, 0}, {4, 0}));
    assert(!cp::segments_intersect({2, 3}, {2, 3}, {0, 0}, {4, 4}));
    assert(cp::segments_intersect({2, 2}, {2, 2}, {0, 0}, {4, 4}));
    assert(cp::segments_intersect({2, 2}, {2, 2}, {2, 2}, {2, 2}));
    assert(!cp::segments_intersect({2, 2}, {2, 2}, {2, 3}, {2, 3}));
    assert(cp::segments_intersect({2, 2}, {0, 0}, {2, 2}, {3, 0}));
    assert(!cp::segments_intersect({0, 4}, {4, 4}, {0, 0}, {4, 0}));
    constexpr auto m = 1'000'000'000;
    assert(cp::segments_intersect({-m, -m}, {m, m}, {-m, m}, {m, -m}));
}

void test_polygon() {
    using Location = cp::PointLocation;
    std::vector<cp::Point> square{{-1, -1}, {3, -1}, {3, 2}, {-1, 2}};
    assert(cp::signed_polygon_area_twice(square) == 24);
    for (int direction = 0; direction < 2; ++direction) {
        for (int x = -4; x <= 6; ++x) {
            for (int y = -4; y <= 6; ++y) {
                auto expected = Location::outside;
                if (x >= -1 && x <= 3 && y >= -1 && y <= 2) {
                    expected = x == -1 || x == 3 || y == -1 || y == 2
                               ? Location::boundary : Location::inside;
                }
                assert(cp::point_in_polygon(square, {x, y}) == expected);
            }
        }
        std::reverse(square.begin(), square.end());
    }
    const std::vector<cp::Point> notch{{0, 0}, {6, 0}, {6, 6}, {3, 3}, {0, 6}};
    assert(cp::point_in_polygon(notch, {3, 4}) == Location::outside);
    assert(cp::point_in_polygon(notch, {3, 3}) == Location::boundary);
    assert(cp::point_in_polygon(notch, {1, 3}) == Location::inside);
    assert(cp::point_in_polygon(notch, {7, 3}) == Location::outside);
    assert(cp::point_in_polygon({}, {0, 0}) == Location::outside);
    assert(cp::signed_polygon_area_twice({}) == 0);
    constexpr auto m = 1'000'000'000;
    std::vector<cp::Point> large{{-m, -m}, {m, -m}, {m, m}, {-m, m}};
    assert(cp::signed_polygon_area_twice(large) == 8'000'000'000'000'000'000LL);
    std::reverse(large.begin(), large.end());
    assert(cp::signed_polygon_area_twice(large) == -8'000'000'000'000'000'000LL);
}

void test_closest_points() {
    std::mt19937 random(817);
    for (int trial = 0; trial < 400; ++trial) {
        std::vector<cp::Point> points(2 + random() % 65);
        auto width = trial % 2 ? 15 : 1'000'000'001;
        for (auto& p : points) {
            p = {int(random() % width) - width / 2, int(random() % width) - width / 2};
        }
        const auto [a, b] = cp::closest_points(points);
        const auto exact = cp::closest_pair(points);
        assert(exact && cp::squared_distance(a, b) == exact->squared_distance);
        assert(std::find(points.begin(), points.end(), a) != points.end());
        assert(std::find(points.begin(), points.end(), b) != points.end());
        if (a == b) assert(std::count(points.begin(), points.end(), a) >= 2);
    }
}

void test_closest_pair() {
    assert(!cp::closest_pair({}));
    assert(!cp::closest_pair({{1, 2}}));
    const auto squared = [](cp::Point a, cp::Point b) {
        const auto dx = a.x - b.x;
        const auto dy = a.y - b.y;
        return dx * dx + dy * dy;
    };
    std::mt19937 random(619);
    for (int trial = 0; trial < 300; ++trial) {
        std::vector<cp::Point> points(2 + random() % 70);
        for (auto& point : points) {
            const auto width = trial % 3 == 0 ? 7 : 999'999'997;
            point = {static_cast<std::int64_t>(random() % width) - width / 2,
                     static_cast<std::int64_t>(random() % width) - width / 2};
        }
        auto distance = std::numeric_limits<std::int64_t>::max();
        for (std::size_t i = 0; i < points.size(); ++i) {
            for (std::size_t j = 0; j < i; ++j) {
                distance = std::min(distance, squared(points[i], points[j]));
            }
        }
        const auto result = cp::closest_pair(points);
        assert(result && result->first < result->second && result->second < points.size());
        assert(result->squared_distance == distance);
        assert(squared(points[result->first], points[result->second]) == distance);
    }
    constexpr auto m = 1'000'000'000;
    assert(cp::closest_pair({{-m, -m}, {m, m}})->squared_distance == 8'000'000'000'000'000'000LL);
    std::vector<cp::Point> collinear;
    for (int i = 499'999; i >= 0; --i) {
        collinear.push_back({0, 10LL * i});
    }
    assert(cp::closest_pair(collinear)->squared_distance == 100);
}

void test_prime_sieve() {
    const cp::PrimeSieve empty(0);
    assert(empty.primes().empty() && !empty.is_prime(0));
    const cp::PrimeSieve sieve(1'000'000);
    assert(sieve.primes().size() == 78'498);
    assert(sieve.primes().front() == 2 && sieve.primes().back() == 999'983);
    for (std::uint32_t n = 1; n <= 10'000; ++n) {
        std::uint32_t divisors = 0;
        auto smallest = n;
        for (std::uint32_t d = 1; d * d <= n; ++d) {
            if (n % d == 0) {
                divisors += d * d == n ? 1 : 2;
                if (d > 1) {
                    smallest = std::min(smallest, d);
                }
            }
        }
        assert(sieve.divisor_count(n) == divisors);
        assert(sieve.is_prime(n) == (divisors == 2));
        if (n > 1) {
            assert(sieve.smallest_prime_factor(n) == smallest);
        }
    }
}

void test_prime_binomial() {
    constexpr unsigned rows = 120;
    for (const std::uint32_t p : {2u, 3u, 13u, 101u, 1'000'000'007u, 4'294'967'291u}) {
        const cp::PrimeBinomial binomial(p, rows);
        std::vector<std::uint32_t> pascal(rows + 1);
        pascal[0] = 1;
        for (unsigned n = 0; n <= rows; ++n) {
            for (unsigned k = 0; k <= rows; ++k) {
                assert(binomial.choose(n, k) == pascal[k]);
            }
            if (n < rows) {
                for (unsigned k = n + 1; k > 0; --k) {
                    pascal[k] = static_cast<std::uint32_t>((std::uint64_t{pascal[k]} + pascal[k - 1]) % p);
                }
            }
        }
    }
    const cp::PrimeBinomial mod_two(2, 1);
    const auto max = std::numeric_limits<std::uint64_t>::max();
    assert(mod_two.choose(max, max / 3) == 1);
    assert(mod_two.choose(max - 1, 1) == 0);
}

void test_edit_distance() {
    assert(cp::edit_distance("", "") == 0);
    assert(cp::edit_distance("", "abc") == 3);
    assert(cp::edit_distance("abc", "") == 3);
    assert(cp::edit_distance("kitten", "sitting") == 3);
    assert(cp::edit_distance(std::string(3'000, 'x'), std::string(3'100, 'y')) == 3'100);
    std::mt19937 random(1108);
    for (int trial = 0; trial < 150; ++trial) {
        std::string a(random() % 20, 'x'), b(random() % 20, 'x');
        for (auto& ch : a) {
            ch = static_cast<char>(random() % 3);
        }
        for (auto& ch : b) {
            ch = static_cast<char>(random() % 3);
        }
        std::vector<std::vector<std::size_t>> table(
            a.size() + 1, std::vector<std::size_t>(b.size() + 1, a.size() + b.size()));
        table[0][0] = 0;
        for (std::size_t i = 0; i <= a.size(); ++i) {
            for (std::size_t j = 0; j <= b.size(); ++j) {
                const auto current = table[i][j];
                if (i < a.size()) {
                    table[i + 1][j] = std::min(table[i + 1][j], current + 1);
                }
                if (j < b.size()) {
                    table[i][j + 1] = std::min(table[i][j + 1], current + 1);
                }
                if (i < a.size() && j < b.size()) {
                    table[i + 1][j + 1] = std::min(table[i + 1][j + 1], current + (a[i] != b[j]));
                }
            }
        }
        assert(cp::edit_distance(a, b) == table.back().back());
        assert(cp::edit_distance(b, a) == table.back().back());
    }
}

void test_knapsack() {
    std::mt19937 random(319);
    for (int trial = 0; trial < 120; ++trial) {
        constexpr std::size_t capacity = 25;
        std::vector<cp::KnapsackItem> items(random() % 12);
        for (auto& item : items) {
            item = {random() % 30, static_cast<std::int64_t>(random() % 50) - 20};
        }
        std::vector<std::int64_t> expected(capacity + 1);
        for (std::size_t mask = 0; mask < (std::size_t{1} << items.size()); ++mask) {
            std::size_t weight = 0;
            std::int64_t value = 0;
            for (std::size_t i = 0; i < items.size(); ++i) {
                if ((mask >> i) & 1) {
                    weight += items[i].weight;
                    value += items[i].value;
                }
            }
            for (; weight <= capacity; ++weight) {
                expected[weight] = std::max(expected[weight], value);
            }
        }
        assert(cp::knapsack_01(capacity, items) == expected);

        std::vector<std::size_t> coins(random() % 9);
        for (auto& coin : coins) {
            coin = random() % 30;
        }
        std::vector<std::size_t> counts(capacity + 1, cp::unreachable_coin_count);
        std::queue<std::size_t> queue;
        counts[0] = 0;
        queue.push(0);
        while (!queue.empty()) {
            const auto sum = queue.front();
            queue.pop();
            for (const auto coin : coins) {
                if (sum + coin <= capacity && counts[sum + coin] == cp::unreachable_coin_count) {
                    counts[sum + coin] = counts[sum] + 1;
                    queue.push(sum + coin);
                }
            }
        }
        assert(cp::minimum_coin_counts(capacity, coins) == counts);
    }
}

void test_hamiltonian_paths() {
    assert(cp::count_hamiltonian_paths(1, {}, 0, 0, 2) == 1);
    assert(cp::count_hamiltonian_paths(1, {}, 0, 0, 1) == 0);
    assert(cp::count_hamiltonian_paths(2, {{0, 0}, {0, 1}, {0, 1}, {1, 0}}, 0, 1, 3) == 2);
    assert(cp::count_hamiltonian_paths(2, {{0, 1}, {1, 0}}, 0, 0, 11) == 0);
    std::mt19937 random(903);
    for (int trial = 0; trial < 140; ++trial) {
        const std::size_t n = 2 + random() % 7;
        const auto start = random() % n;
        const auto finish = (start + 1 + random() % (n - 1)) % n;
        const auto mod = 1 + random() % 100'000;
        std::vector<std::pair<std::size_t, std::size_t>> edges;
        std::vector<std::vector<unsigned>> count(n, std::vector<unsigned>(n));
        std::vector<std::size_t> middle;
        for (std::size_t u = 0; u < n; ++u) {
            if (u != start && u != finish) {
                middle.push_back(u);
            }
            for (std::size_t v = 0; v < n; ++v) {
                count[u][v] = static_cast<unsigned>(random() % 3);
                for (unsigned i = 0; i < count[u][v]; ++i) {
                    edges.emplace_back(u, v);
                }
            }
        }
        std::uint64_t expected = 0;
        do {
            auto u = start;
            std::uint64_t ways = 1;
            for (const auto v : middle) {
                ways *= count[u][v];
                u = v;
            }
            expected += ways * count[u][finish];
        } while (std::next_permutation(middle.begin(), middle.end()));
        assert(cp::count_hamiltonian_paths(n, edges, start, finish, mod) == expected % mod);
    }
    constexpr std::uint32_t mod = 4'294'967'295;
    std::vector<std::pair<std::size_t, std::size_t>> complete;
    std::uint64_t expected = 1;
    for (std::size_t u = 0; u < 20; ++u) {
        for (std::size_t v = 0; v < 20; ++v) {
            if (u != v) {
                complete.emplace_back(u, v);
            }
        }
        if (u >= 1 && u <= 18) {
            expected = expected * u % mod;
        }
    }
    assert(cp::count_hamiltonian_paths(20, complete, 0, 19, mod) == expected);
}

}  // namespace

int main() {
    test_segment_intersection();
    test_polygon();
    test_closest_pair();
    test_closest_points();
    test_prime_sieve();
    test_prime_binomial();
    test_edit_distance();
    test_knapsack();
    test_hamiltonian_paths();
}
