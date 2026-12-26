// SPDX-License-Identifier: MIT
#include "dynamic-programming/longest_common_subsequence.hpp"
#include "geometry/convex_hull.hpp"
#include "graphs/minimum_spanning_forest.hpp"
#include "graphs/shortest_paths.hpp"
#include "mathematics/binomial.hpp"
#include "numerical-algorithms/convolution.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

void test_binomial_pascal() {
    constexpr auto maximum = std::numeric_limits<std::uint64_t>::max();
    std::vector<std::optional<std::uint64_t>> row(151, 0);
    row[0] = 1;
    for (std::size_t n = 0; n < row.size(); ++n) {
        for (std::size_t k = 0; k <= n; ++k) {
            assert(cp::binomial(n, k) == row[k]);
        }
        assert(cp::binomial(n, n + 1) == 0);
        for (auto k = n + 1; k > 0 && k < row.size(); --k) {
            if (row[k] && row[k - 1] && *row[k] <= maximum - *row[k - 1]) {
                row[k] = *row[k] + *row[k - 1];
            } else {
                row[k] = std::nullopt;
            }
        }
    }
}

void test_lcs_subsets() {
    std::mt19937 rng(355);
    for (int trial = 0; trial < 500; ++trial) {
        std::string first(rng() % 10, 'a'), second(rng() % 10, 'a');
        for (auto& ch : first) {
            ch = static_cast<char>('a' + rng() % 4);
        }
        for (auto& ch : second) {
            ch = static_cast<char>('a' + rng() % 4);
        }
        std::size_t expected = 0;
        for (unsigned mask = 0; mask < (1u << first.size()); ++mask) {
            std::size_t length = 0;
            std::size_t cursor = 0;
            for (std::size_t i = 0; i < first.size(); ++i) {
                if ((mask & (1u << i)) != 0) {
                    cursor = second.find(first[i], cursor);
                    if (cursor == std::string::npos) {
                        break;
                    }
                    ++length;
                    ++cursor;
                }
            }
            if (cursor != std::string::npos) {
                expected = std::max(expected, length);
            }
        }
        assert(cp::lcs_length(first, second) == expected);
        assert(cp::lcs_length(second, first) == expected);
    }
}

void test_dijkstra_floyd_warshall() {
    std::mt19937 rng(427);
    constexpr std::size_t count = 8;
    constexpr std::uint64_t infinity = 100'000;
    for (int trial = 0; trial < 240; ++trial) {
        std::vector<std::vector<cp::WeightedEdge>> graph(count);
        std::vector<std::vector<std::uint64_t>> baseline(count, std::vector<std::uint64_t>(count, infinity));
        for (std::size_t i = 0; i < count; ++i) {
            baseline[i][i] = 0;
        }
        const auto edges = rng() % 50;
        for (std::size_t i = 0; i < edges; ++i) {
            const auto from = rng() % count;
            const auto to = rng() % count;
            const auto weight = static_cast<std::uint64_t>(rng() % 25);
            graph[from].push_back({to, weight});
            baseline[from][to] = std::min(baseline[from][to], weight);
        }
        for (std::size_t k = 0; k < count; ++k) {
            for (std::size_t from = 0; from < count; ++from) {
                for (std::size_t to = 0; to < count; ++to) {
                    baseline[from][to] = std::min(baseline[from][to], baseline[from][k] + baseline[k][to]);
                }
            }
        }
        for (std::size_t from = 0; from < count; ++from) {
            const auto actual = cp::shortest_paths(graph, from);
            for (std::size_t to = 0; to < count; ++to) {
                if (baseline[from][to] == infinity) {
                    assert(!actual[to]);
                } else {
                    assert(actual[to] == baseline[from][to]);
                }
            }
        }
    }
}

void test_forest_prim() {
    std::mt19937 rng(294);
    constexpr std::size_t count = 8;
    for (int trial = 0; trial < 300; ++trial) {
        std::vector<cp::UndirectedWeightedEdge> edges;
        const auto edge_count = rng() % 35;
        for (std::size_t i = 0; i < edge_count; ++i) {
            edges.push_back({rng() % count, rng() % count, static_cast<int>(rng() % 40) - 20});
        }

        std::vector<bool> seen(count);
        std::size_t components = 0;
        std::int64_t optimum = 0;
        for (std::size_t root = 0; root < count; ++root) {
            if (seen[root]) {
                continue;
            }
            ++components;
            seen[root] = true;
            for (;;) {
                const cp::UndirectedWeightedEdge* best = nullptr;
                for (const auto& edge : edges) {
                    if (seen[edge.first] != seen[edge.second] && (!best || edge.weight < best->weight)) {
                        best = &edge;
                    }
                }
                if (!best) {
                    break;
                }
                seen[best->first] = seen[best->second] = true;
                optimum += best->weight;
            }
        }

        const auto result = cp::minimum_spanning_forest(count, edges);
        assert(result.components == components);
        assert(result.edge_indices.size() == count - components);
        cp::DisjointSet groups(count);
        std::int64_t actual = 0;
        for (const auto index : result.edge_indices) {
            assert(index < edges.size());
            const auto& edge = edges[index];
            assert(groups.unite(edge.first, edge.second));
            actual += edge.weight;
        }
        for (const auto& edge : edges) {
            assert(groups.connected(edge.first, edge.second));
        }
        assert(actual == optimum);
    }
}

void test_fft_judge_scale() {
    constexpr std::size_t count = 100'000;
    std::vector<double> values(count + 1, 100.0);
    values[0] = 0;
    const auto product = cp::convolve(values, values);
    assert(product.size() == 2 * count + 1);
    assert(std::llround(product[0]) == 0 && std::llround(product[1]) == 0);
    for (std::size_t i = 2; i <= 2 * count; ++i) {
        const auto expected = static_cast<long long>(std::min(i - 1, 2 * count + 1 - i)) * 10'000;
        assert(std::llround(product[i]) == expected);
    }
}

int main() {
    test_binomial_pascal();
    test_lcs_subsets();
    test_dijkstra_floyd_warshall();
    test_forest_prim();
    test_fft_judge_scale();
}
