// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "geometry/furthest_pair.hpp"
#include "geometry/hull_diameter.hpp"
#include "numerical-algorithms/formal_power_series.hpp"
#include "strings/palindromic_tree.hpp"

namespace {

std::int64_t distance_squared(cp::Point a, cp::Point b) {
    const auto x = a.x - b.x;
    const auto y = a.y - b.y;
    return x * x + y * y;
}

void test_furthest_pair() {
    assert(!cp::furthest_pair({}));
    assert(!cp::furthest_pair({{0, 0}}));
    const auto equal = cp::furthest_pair({{2, 3}, {2, 3}, {2, 3}});
    assert(equal->first == 0 && equal->second == 1 && equal->squared_distance == 0);
    const auto extreme = cp::furthest_pair({{-1000000000, -1000000000}, {1000000000, 1000000000}});
    assert(extreme->squared_distance == 8000000000000000000LL);

    std::mt19937 random(53916);
    std::uniform_int_distribution<int> coordinate(-7, 7);
    for (std::size_t trial = 0; trial < 2500; ++trial) {
        std::vector<cp::Point> points(2 + trial % 26);
        for (auto& point : points) {
            point = {coordinate(random), coordinate(random)};
        }
        const auto result = cp::furthest_pair(points);
        assert(result && result->first < result->second && result->second < points.size());
        assert(result->squared_distance == distance_squared(points[result->first], points[result->second]));
        std::int64_t expected = 0;
        for (std::size_t i = 0; i < points.size(); ++i) {
            for (std::size_t j = 0; j < i; ++j) {
                expected = std::max(expected, distance_squared(points[i], points[j]));
            }
        }
        assert(result->squared_distance == expected);
    }
}

void test_series_inverse() {
    constexpr std::uint32_t mod = 998244353;
    assert(cp::invert_formal_power_series({}, 0).empty());
    for (const auto& invalid : std::vector<std::vector<std::uint32_t>>{{}, {0, 1}, {mod, 1}}) {
        bool rejected = false;
        try {
            cp::invert_formal_power_series(invalid, 1);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        assert(rejected);
    }
    bool oversized = false;
    try {
        cp::invert_formal_power_series({1}, (std::size_t{1} << 22) + 1);
    } catch (const std::length_error&) {
        oversized = true;
    }
    assert(oversized);

    std::mt19937 random(56287);
    for (std::size_t count = 1; count <= 137; ++count) {
        std::vector<std::uint32_t> series(1 + random() % (2 * count));
        for (auto& coefficient : series) {
            coefficient = random();
        }
        if (series[0] % mod == 0) {
            series[0] = 1;
        }
        const auto inverse = cp::invert_formal_power_series(series, count);
        assert(inverse.size() == count);
        for (std::size_t degree = 0; degree < count; ++degree) {
            std::uint64_t product = 0;
            for (std::size_t i = 0; i <= degree && i < series.size(); ++i) {
                product = (product + std::uint64_t{series[i]} * inverse[degree - i]) % mod;
            }
            assert(product == (degree == 0 ? 1U : 0U));
        }
    }
    std::vector<std::uint32_t> series(32769);
    series[0] = 1;
    series[1] = mod - 1;
    assert(cp::invert_formal_power_series(series, series.size()) ==
           std::vector<std::uint32_t>(series.size(), 1));
}

void test_palindromic_tree() {
    cp::PalindromicTree empty;
    assert(empty.palindromes().empty());
    assert(empty.longest_suffix_length() == 0);
    bool rejected = false;
    try {
        empty.append('Z');
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected && empty.distinct_count() == 0 && empty.append('z') == 1);

    for (unsigned mask = 0; mask < 1024; ++mask) {
        cp::PalindromicTree tree;
        std::string text;
        std::map<std::string, std::size_t> expected;
        std::map<std::string, std::size_t> ids;
        for (unsigned i = 0; i < 10; ++i) {
            text.push_back((mask >> i) & 1 ? 'b' : 'a');
            const auto count = tree.append(text.back());
            std::vector<std::string> suffixes;
            for (std::size_t start = 0; start < text.size(); ++start) {
                const auto suffix = text.substr(start);
                if (std::equal(suffix.begin(), suffix.end(), suffix.rbegin())) {
                    ++expected[suffix];
                    suffixes.push_back(suffix);
                }
            }
            assert(count == expected.size());
            const auto& longest = suffixes.front();
            assert(tree.longest_suffix_length() == longest.size());
            const auto found = ids.emplace(longest, ids.size() + 1);
            assert(tree.longest_suffix_id() == found.first->second);
            const auto links = tree.links(found.first->second);
            const auto parent = longest.size() < 3 ? static_cast<std::int64_t>(longest.size()) - 2
                : static_cast<std::int64_t>(ids.at(longest.substr(1, longest.size() - 2)));
            assert(links.parent == parent);
            assert(links.suffix == (suffixes.size() == 1 ? 0 : ids.at(suffixes[1])));
            std::map<std::string, std::size_t> observed;
            for (const auto& entry : tree.palindromes()) {
                const auto palindrome = text.substr(entry.first_begin, entry.length);
                assert(text.find(palindrome) == entry.first_begin);
                assert(observed.emplace(palindrome, entry.occurrences).second);
            }
            assert(expected == observed);
        }
    }

    cp::PalindromicTree repeated;
    for (std::size_t i = 0; i < 100000; ++i) {
        assert(repeated.append('a') == i + 1);
    }
    const auto entries = repeated.palindromes();
    assert(entries.size() == 100000 && entries.front().occurrences == 100000);
    assert(entries.back().length == 100000 && entries.back().occurrences == 1);
}

}  // namespace

int main() {
    test_furthest_pair();
    test_series_inverse();
    test_palindromic_tree();
}
