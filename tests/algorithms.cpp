// SPDX-License-Identifier: MIT

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#include "data-structures/point_range_fold.hpp"
#include "data-structures/segment_tree.hpp"
#include "dynamic-programming/longest_common_subsequence.hpp"
#include "geometry/convex_hull.hpp"
#include "geometry/integer_point.hpp"
#include "graphs/dinic_flow.hpp"
#include "graphs/flow_network.hpp"
#include "graphs/shortest_paths.hpp"
#include "mathematics/binomial.hpp"
#include "numerical-algorithms/convolution.hpp"
#include "strings/suffix_array.hpp"

void test_point_range_fold() {
    std::vector<std::string> values{"a", "b", "c", "d", "e"};
    auto concat = [](const std::string& a, const std::string& b) { return a + b; };
    cp::PointRangeFold tree(values.size(), std::string{}, concat);
    for (std::size_t i = 0; i < values.size(); ++i) {
        tree.set(i, values[i]);
    }
    assert(tree.fold(0, 5) == "abcde");
    assert(tree.fold(1, 4) == "bcd");
    assert(tree.fold(3, 3).empty());
    tree.set(2, "X");
    assert(tree.fold(0, 5) == "abXde");
    assert(tree.fold(2, 5) == "Xde");
    cp::PointRangeFold empty(0, std::string{}, concat);
    assert(empty.fold(0, 0).empty());
}

void test_segment_tree() {
    const auto join = [](const std::string& a, const std::string& b) { return a + b; };
    cp::SegmentTree<std::string, decltype(join)> tree({"a", "bc", "d", "e", "f"}, "", join);
    assert(tree.fold(0, 5) == "abcdef");
    assert(tree.fold(1, 4) == "bcde");
    assert(tree.fold(2, 2).empty());
    tree.set(2, "XYZ");
    assert(tree.fold(1, 5) == "bcXYZef");
    const cp::SegmentTree<std::string, decltype(join)> empty({}, "", join);
    assert(empty.fold(0, 0).empty());
}

void test_shortest_paths() {
    const auto cap = std::numeric_limits<std::uint64_t>::max();
    const std::vector<std::vector<cp::WeightedEdge>> graph = {
        {{1, 8}, {2, 2}, {3, cap}},
        {},
        {{1, 1}},
        {{4, 1}, {0, 1}},
        {},
    };
    const auto distances = cp::shortest_paths(graph, 0);
    assert(distances[0] == 0 && distances[1] == 3 && distances[2] == 2);
    assert(distances[3] == cap && !distances[4]);
    const auto paths = cp::shortest_paths_with_predecessors(graph, 0);
    assert(paths.distance == distances);
    assert((paths.path_to(1) == std::vector<std::size_t>{0, 2, 1}));
    assert((paths.path_to(3) == std::vector<std::size_t>{0, 3}));
    assert(paths.path_to(4).empty());

    const std::vector<std::vector<cp::WeightedEdge>> zero_cycle{
        {}, {{2, 0}, {1, 0}, {0, 4}, {0, 1}}, {{1, 0}, {3, 0}}, {{2, 0}},
    };
    const auto from_one = cp::shortest_paths_with_predecessors(zero_cycle, 1);
    assert(from_one.distance[0] == 1 && from_one.distance[3] == 0);
    assert((from_one.path_to(1) == std::vector<std::size_t>{1}));
    assert((from_one.path_to(3) == std::vector<std::size_t>{1, 2, 3}));
}

void test_dinic_flow() {
    constexpr int sink = 150'000;
    cp::DinicFlow chain(sink+1);
    for (int v = 0; v < sink; ++v) {
        chain.add_arc(v,v+1,8);
    }
    assert(chain.send(0,sink,3) == 3);
    assert(chain.send(0,sink) == 5);
    assert(chain.levels(0)[sink] == -1);
}

void test_flow() {
    cp::FlowNetwork reroute(6);
    reroute.add_arc(0, 1, 1);
    reroute.add_arc(0, 2, 1);
    reroute.add_arc(1, 3, 1);
    reroute.add_arc(1, 4, 1);
    reroute.add_arc(2, 3, 1);
    reroute.add_arc(3, 5, 1);
    reroute.add_arc(4, 5, 1);
    assert(reroute.send(0, 5, 1) == 1);
    assert(reroute.send(0, 5) == 1);
    assert(reroute.send(0, 5) == 0);

    // For small random networks, enumerate all cuts as an independent oracle.
    std::mt19937 rng(129);
    constexpr unsigned count = 6;
    for (int trial = 0; trial < 100; ++trial) {
        cp::FlowNetwork network(count);
        std::uint64_t capacities[count][count]{};
        for (unsigned i = 0; i < count; ++i) {
            for (unsigned j = 0; j < count; ++j) {
                capacities[i][j] = rng() % 12;
                network.add_arc(i, j, capacities[i][j] / 2);
                network.add_arc(i, j, capacities[i][j] - capacities[i][j] / 2);
            }
        }

        auto minimum_cut = std::numeric_limits<std::uint64_t>::max();
        for (unsigned middle = 0; middle < (1u << (count - 2)); ++middle) {
            const unsigned source_side = (middle << 1) | 1u;
            std::uint64_t cut = 0;
            for (unsigned i = 0; i < count; ++i) {
                for (unsigned j = 0; j < count; ++j) {
                    if ((source_side & (1u << i)) && !(source_side & (1u << j))) {
                        cut += capacities[i][j];
                    }
                }
            }
            minimum_cut = std::min(minimum_cut, cut);
        }
        assert(network.send(0, count - 1) == minimum_cut);
        const auto reachable = network.residual_reachable(0);
        assert(reachable[0] && !reachable[count - 1]);
        std::uint64_t actual_cut = 0;
        for (unsigned i = 0; i < count; ++i) {
            for (unsigned j = 0; j < count; ++j) {
                if (reachable[i] && !reachable[j]) {
                    actual_cut += capacities[i][j];
                }
            }
        }
        assert(actual_cut == minimum_cut);
    }
}

void test_deep_flow() {
    constexpr std::size_t vertices = 200'000;
    cp::FlowNetwork chain(vertices);
    for (std::size_t i = 1; i < vertices; ++i) {
        chain.add_arc(i - 1, i, 5);
    }
    assert(chain.send(0, vertices - 1, 2) == 2);
    assert(chain.send(0, vertices - 1) == 3);
    assert(!chain.residual_reachable(0).back());
}

void test_suffix_array() {
    assert(cp::suffix_array("").empty());
    assert((cp::suffix_array("banana") == std::vector<std::size_t>{5, 3, 1, 0, 4, 2}));
    for (unsigned bits = 0; bits < 256; ++bits) {
        std::string text(8, '\0');
        for (unsigned i = 0; i < text.size(); ++i) {
            if (bits & (1u << i)) {
                text[i] = 'x';
            }
        }
        auto order = cp::suffix_array(text);
        assert(order.size() == text.size());
        assert(std::is_sorted(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
            return text.substr(a) < text.substr(b);
        }));
        std::sort(order.begin(), order.end());
        for (std::size_t i = 0; i < order.size(); ++i) {
            assert(order[i] == i);
        }
    }
    std::string periodic;
    for (unsigned i = 0; i < 100'000; ++i) {
        periodic += "ab";
    }
    const auto order = cp::suffix_array(periodic);
    assert(order.size() == periodic.size());
    for (std::size_t i = 0; i < 100'000; ++i) {
        assert(order[i] == periodic.size() - 2 - 2 * i);
        assert(order[100'000 + i] == periodic.size() - 1 - 2 * i);
    }
    const std::string high_bytes{static_cast<char>(255), static_cast<char>(128), 'a'};
    assert((cp::suffix_array(high_bytes) == std::vector<std::size_t>{2, 1, 0}));
}

void test_suffix_array_random_bytes() {
    std::mt19937 random(2027);
    for (std::size_t length = 1; length <= 160; ++length) {
        for (const unsigned alphabet : {2, 7, 256}) {
            std::string text(length, '\0');
            for (auto& byte : text) {
                byte = static_cast<char>(random() % alphabet);
            }
            std::vector<std::size_t> expected(length);
            std::iota(expected.begin(), expected.end(), std::size_t{0});
            std::sort(expected.begin(), expected.end(), [&](std::size_t a, std::size_t b) {
                return text.compare(a, length - a, text, b, length - b) < 0;
            });
            const auto order = cp::suffix_array(text);
            assert(order == expected);
            // Also compare the fallback directly on inputs where doubling exits early.
            std::vector<std::size_t> symbols(length + 1);
            for (std::size_t i = 0; i < length; ++i) {
                symbols[i] = static_cast<unsigned char>(text[i]) + 1u;
            }
            auto induced = cp::detail::induce_suffix_order(symbols, 257);
            assert(induced.front() == length);
            induced.erase(induced.begin());
            assert(induced == expected);
            const auto prefixes = cp::longest_common_prefixes(text, order);
            assert(prefixes.size() == length - 1);
            for (std::size_t i = 0; i + 1 < length; ++i) {
                const auto a = expected[i];
                const auto b = expected[i + 1];
                std::size_t match = 0;
                while (match < length - std::max(a, b) && text[a + match] == text[b + match]) {
                    ++match;
                }
                assert(prefixes[i] == match);
            }
        }
    }
}

void test_binomial() {
    assert(cp::binomial(3, 5) == 0);
    assert(cp::binomial(60, 0) == 1);
    assert(cp::binomial(30, 6) == 593775);
    assert(cp::binomial(67, 33) == 14226520737620288370ULL);
    assert(!cp::binomial(68, 34));
    constexpr auto cap = std::numeric_limits<std::uint64_t>::max();
    assert(cp::binomial(cap, 1) == cap);
}

void test_convex_hull() {
    assert(cp::convex_hull({}).empty());
    assert((cp::convex_hull({{2, 2}, {3, 3}, {0, 0}}) == std::vector<cp::Point>{{0, 0}, {3, 3}}));
    const auto hull = cp::convex_hull({{4, 4}, {2, 2}, {4, 0}, {0, 0}, {0, 4}, {0, 0}, {2, 4}});
    assert((hull == std::vector<cp::Point>{{0, 0}, {4, 0}, {4, 4}, {0, 4}}));
    const auto boundary = cp::convex_hull_boundary({{4, 4}, {2, 2}, {4, 0}, {0, 0}, {0, 4}, {0, 0}, {2, 4}});
    assert((boundary == std::vector<cp::Point>{{0, 0}, {4, 0}, {4, 4}, {2, 4}, {0, 4}}));
    assert((cp::convex_hull_boundary({{3, 3}, {2, 2}, {2, 2}, {0, 0}}) ==
            std::vector<cp::Point>{{0, 0}, {2, 2}, {3, 3}}));
    constexpr std::int64_t edge = 1'000'000'000;
    assert(cp::orientation({-edge, -edge}, {edge, -edge}, {edge, edge}) > 0);
}

void test_lcs() {
    assert(cp::lcs_length("", "abc") == 0);
    assert(cp::lcs_length("ABCBDAB", "BDCABA") == 4);
    assert(cp::lcs_length("BDCABA", "ABCBDAB") == 4);
    assert(cp::lcs_length("aaaaa", "aaa") == 3);
    assert(cp::lcs_length("xyz", "abc") == 0);
}

void test_convolution() {
    assert(cp::convolve({}, {1}).empty());
    assert(cp::convolve({2}, {3}) == std::vector<double>{6});
    std::mt19937 rng(142);
    for (std::size_t n = 1; n < 17; ++n) {
        for (std::size_t m = 1; m < 11; ++m) {
            std::vector<double> a(n);
            std::vector<double> b(m);
            for (auto& value : a) {
                value = static_cast<int>(rng() % 21) - 10;
            }
            for (auto& value : b) {
                value = static_cast<int>(rng() % 21) - 10;
            }
            std::vector<double> expected(n + m - 1);
            for (std::size_t i = 0; i < n; ++i) {
                for (std::size_t j = 0; j < m; ++j) {
                    expected[i + j] += a[i] * b[j];
                }
            }
            const auto actual = cp::convolve(a, b);
            assert(actual.size() == expected.size());
            for (std::size_t i = 0; i < actual.size(); ++i) {
                assert(std::abs(actual[i] - expected[i]) < 1e-8);
            }
        }
    }
}

int main() {
    test_point_range_fold();
    test_segment_tree();
    test_shortest_paths();
    test_dinic_flow();
    test_flow();
    test_deep_flow();
    test_suffix_array();
    test_suffix_array_random_bytes();
    test_binomial();
    test_convex_hull();
    test_lcs();
    test_convolution();
}
