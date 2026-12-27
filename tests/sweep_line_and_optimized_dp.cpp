// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>

#include "data-structures/li_chao_tree.hpp"
#include "dynamic-programming/divide_conquer_dp.hpp"
#include "dynamic-programming/knuth_optimization.hpp"
#include "dynamic-programming/min_plus_convolution.hpp"
#include "geometry/orthogonal_intersections.hpp"
#include "geometry/rectangle_union.hpp"
#include "geometry/static_rectangle_sum.hpp"

namespace {

void test_rectangle_union() {
    const auto empty = cp::rectangle_union({{1, 0, 1, 3}});
    assert(empty.area == 0 && empty.perimeter == 0);
    const auto joined = cp::rectangle_union({{0, 0, 1, 1}, {1, 0, 2, 1}, {0, 0, 1, 1}});
    assert(joined.area == 2 && joined.perimeter == 6);
    const auto hole = cp::rectangle_union(
        {{0, 0, 3, 1}, {0, 2, 3, 3}, {0, 1, 1, 2}, {2, 1, 3, 2}});
    assert(hole.area == 8 && hole.perimeter == 16);
    const auto large = cp::rectangle_union({{-1'000'000'000, -1'000'000'000, 1'000'000'000, 1'000'000'000}});
    assert(large.area == 4'000'000'000'000'000'000LL && large.perimeter == 8'000'000'000LL);
    std::mt19937 random(712);
    for (int trial = 0; trial < 300; ++trial) {
        constexpr int side = 11;
        std::array<std::array<bool, side>, side> covered{};
        std::vector<cp::AxisAlignedRectangle> rectangles;
        for (unsigned i = 0, size = random() % 24; i < size; ++i) {
            const int a = static_cast<int>(random() % side);
            const int b = static_cast<int>(random() % side);
            const int c = static_cast<int>(random() % side);
            const int d = static_cast<int>(random() % side);
            const cp::AxisAlignedRectangle rectangle{
                std::min(a, b), std::min(c, d), std::max(a, b), std::max(c, d)};
            rectangles.push_back(rectangle);
            for (int x = rectangle.left; x < rectangle.right; ++x) {
                for (int y = rectangle.bottom; y < rectangle.top; ++y) {
                    covered[x][y] = true;
                }
            }
        }
        cp::RectangleUnion expected;
        for (int x = 0; x < side; ++x) {
            for (int y = 0; y < side; ++y) {
                if (covered[x][y]) {
                    ++expected.area;
                    expected.perimeter += (x == 0 || !covered[x - 1][y])
                        + (x + 1 == side || !covered[x + 1][y])
                        + (y == 0 || !covered[x][y - 1])
                        + (y + 1 == side || !covered[x][y + 1]);
                }
            }
        }
        const auto actual = cp::rectangle_union(rectangles);
        assert(actual.area == expected.area && actual.perimeter == expected.perimeter);
    }
}

void test_orthogonal_intersections() {
    constexpr auto max = std::numeric_limits<std::int64_t>::max();
    assert(cp::count_orthogonal_intersections({{0, max, max}, {max, max, max}},
                                              {{max, 1, max}}) == 2);
    assert(cp::count_orthogonal_intersections({}, {{1, 2, 3}}) == 0);
    std::mt19937 random(79);
    const auto coordinate = [&] { return static_cast<std::int64_t>(random() % 11) - 5; };
    for (int trial = 0; trial < 200; ++trial) {
        std::vector<cp::HorizontalSegment> horizontal;
        std::vector<cp::VerticalSegment> vertical;
        for (unsigned i = 0, size = random() % 60; i < size; ++i) {
            const auto a = coordinate(), b = coordinate(), c = coordinate();
            if (random() % 2 == 0) {
                horizontal.push_back({std::min(a, b), std::max(a, b), c});
            } else {
                vertical.push_back({c, std::min(a, b), std::max(a, b)});
            }
        }
        std::int64_t expected = 0;
        for (const auto& h : horizontal) {
            for (const auto& v : vertical) {
                expected += h.left <= v.x && v.x <= h.right && v.bottom <= h.y && h.y <= v.top;
            }
        }
        assert(cp::count_orthogonal_intersections(horizontal, vertical) == expected);
    }
    std::vector<cp::HorizontalSegment> horizontal(50'000, {0, 100, 10});
    std::vector<cp::VerticalSegment> vertical(50'000, {100, 0, 10});
    assert(cp::count_orthogonal_intersections(horizontal, vertical) == 2'500'000'000LL);
}

void test_static_rectangle_sum() {
    std::mt19937 random(311);
    const auto coordinate = [&] { return static_cast<std::int64_t>(random() % 11) - 5; };
    for (int trial = 0; trial < 200; ++trial) {
        std::vector<cp::WeightedPoint> points;
        std::vector<cp::RectangleSumQuery> queries;
        for (unsigned i = 0, size = random() % 80; i < size; ++i) {
            points.push_back({coordinate(), coordinate(), coordinate()});
        }
        for (unsigned i = 0, size = random() % 50; i < size; ++i) {
            const auto a = coordinate(), b = coordinate(), c = coordinate(), d = coordinate();
            queries.push_back({std::min(a, b), std::min(c, d), std::max(a, b), std::max(c, d)});
        }
        const auto answers = cp::static_rectangle_sums(points, queries);
        assert(answers.size() == queries.size());
        for (std::size_t i = 0; i < queries.size(); ++i) {
            const auto& q = queries[i];
            std::int64_t expected = 0;
            for (const auto& p : points) {
                if (q.left <= p.x && p.x < q.right && q.bottom <= p.y && p.y < q.top) {
                    expected += p.weight;
                }
            }
            assert(answers[i] == expected);
        }
    }
}

void test_divide_conquer_dp() {
    std::mt19937 random(41);
    constexpr auto infinity = std::numeric_limits<std::int64_t>::max() / 2;
    for (int trial = 0; trial < 150; ++trial) {
        const std::size_t n = 1 + random() % 35;
        std::vector<std::int64_t> prefix(n + 1);
        for (std::size_t i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + random() % 20;
        }
        const auto cost = [&](std::size_t begin, std::size_t end) {
            const auto sum = prefix[end] - prefix[begin];
            return sum * sum;
        };
        std::vector<std::int64_t> previous(n + 1, infinity);
        previous[0] = 0;
        assert(!cp::monotone_partition_cost<std::int64_t>(n, 0, cost));
        assert(!cp::monotone_partition_cost<std::int64_t>(n, n + 1, cost));
        assert(cp::monotone_partition_cost<std::int64_t>(0, 0, cost) == 0);
        for (std::size_t groups = 1; groups <= n; ++groups) {
            std::vector<std::int64_t> current(n + 1, infinity);
            for (std::size_t end = groups; end <= n; ++end) {
                for (std::size_t split = groups - 1; split < end; ++split) {
                    current[end] = std::min(current[end], previous[split] + cost(split, end));
                }
            }
            assert(cp::monotone_partition_cost<std::int64_t>(n, groups, cost) == current[n]);
            previous.swap(current);
        }
    }
}

void test_knuth_optimization() {
    std::mt19937 random(45);
    for (int trial = 0; trial < 180; ++trial) {
        const std::size_t n = 2 + random() % 35;
        std::vector<std::int64_t> prefix(n + 1);
        for (std::size_t i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + (trial % 5 == 0 ? 0 : random() % 10);
        }
        const auto cost = [&](std::size_t begin, std::size_t end) {
            return prefix[end] - prefix[begin];
        };
        std::vector<std::vector<std::int64_t>> slow(n + 1, std::vector<std::int64_t>(n + 1));
        for (std::size_t length = 2; length <= n; ++length) {
            for (std::size_t begin = 0; begin + length <= n; ++begin) {
                const auto end = begin + length;
                auto best = std::numeric_limits<std::int64_t>::max();
                for (std::size_t split = begin + 1; split < end; ++split) {
                    best = std::min(best, slow[begin][split] + slow[split][end]);
                }
                slow[begin][end] = cost(begin, end) + best;
            }
        }
        assert(cp::knuth_interval_cost<std::int64_t>(0, cost) == 0);
        assert(cp::knuth_interval_cost<std::int64_t>(1, cost) == 0);
        assert(cp::knuth_interval_cost<std::int64_t>(n, cost) == slow[0][n]);
    }
}

void test_min_plus_convolution() {
    std::mt19937 random(8);
    for (int trial = 0; trial < 330; ++trial) {
        std::vector<std::int64_t> a(random() % 60), b(random() % 60);
        const auto actual_empty = cp::min_plus_convex(a, std::vector<std::int64_t>{});
        assert(actual_empty.empty());
        if (a.empty() || b.empty()) {
            assert(cp::min_plus_convex(a, b).empty());
            continue;
        }
        auto slope = std::int64_t{-28};
        for (std::size_t i = 1; i < a.size(); ++i) {
            slope += static_cast<std::int64_t>(random() % 4);
            a[i] = a[i - 1] + slope;
        }
        for (auto& value : b) {
            value = static_cast<std::int64_t>(random() % 80) - 40;
        }
        std::vector<std::int64_t> expected(a.size() + b.size() - 1,
                                           std::numeric_limits<std::int64_t>::max());
        for (std::size_t i = 0; i < a.size(); ++i) {
            for (std::size_t j = 0; j < b.size(); ++j) {
                expected[i + j] = std::min(expected[i + j], a[i] + b[j]);
            }
        }
        assert(cp::min_plus_convex(a, b) == expected);
    }
}

void test_li_chao_tree() {
    cp::LiChaoTree empty({});
    empty.add_line({2, 1});
    empty.add_segment(0, 2, {2, 1});
    assert(!empty.minimum(1));
    cp::LiChaoTree extreme({2, 2});
    extreme.add_line({0, std::numeric_limits<std::int64_t>::max()});
    assert(extreme.minimum(2) == std::numeric_limits<std::int64_t>::max());
    extreme.add_segment(1, 2, {0, -7});
    assert(extreme.minimum(2) == std::numeric_limits<std::int64_t>::max());
    extreme.add_segment(2, 3, {0, -8});
    assert(extreme.minimum(2) == -8);
    struct Segment {
        std::int64_t left, right;
        cp::AffineLine line;
    };
    std::mt19937 random(321);
    for (int trial = 0; trial < 110; ++trial) {
        const auto pos = [&] { return static_cast<std::int64_t>(random() % 601) - 300; };
        std::vector<std::int64_t> xs(1 + random() % 60);
        for (auto& x : xs) {
            x = pos();
        }
        cp::LiChaoTree tree(xs);
        std::vector<Segment> lines;
        for (int step = 0; step < 230; ++step) {
            const cp::AffineLine line{pos() % 5, pos()};
            if (random() % 8 == 0) {
                tree.add_line(line);
                lines.push_back({-301, 301, line});
            } else if (random() % 2 == 0) {
                const auto a = pos(), b = pos();
                lines.push_back({std::min(a, b), std::max(a, b), line});
                tree.add_segment(lines.back().left, lines.back().right, line);
            }
            const auto x = xs[random() % xs.size()];
            std::optional<std::int64_t> expected;
            for (const auto& segment : lines) {
                if (segment.left <= x && x < segment.right) {
                    const auto value = segment.line.evaluate(x);
                    if (!expected || value < *expected) {
                        expected = value;
                    }
                }
            }
            assert(tree.minimum(x) == expected);
            assert(!tree.minimum(301));
        }
    }
}

}  // namespace

int main() {
    test_rectangle_union();
    test_orthogonal_intersections();
    test_static_rectangle_sum();
    test_divide_conquer_dp();
    test_knuth_optimization();
    test_min_plus_convolution();
    test_li_chao_tree();
}
