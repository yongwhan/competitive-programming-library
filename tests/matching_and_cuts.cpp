// SPDX-License-Identifier: MIT
#include "graphs/blossom_matching.hpp"
#include "graphs/gomory_hu_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

std::size_t check_matching(const cp::AdjacencyList& graph, const std::vector<std::size_t>& mate) {
    assert(mate.size() == graph.size());
    std::size_t count = 0;
    for (std::size_t u = 0; u < graph.size(); ++u) {
        const auto v = mate[u];
        if (v != graph.size()) {
            assert(v < graph.size() && u != v && mate[v] == u);
            assert(std::find(graph[u].begin(), graph[u].end(), v) != graph[u].end());
            count += u < v;
        }
    }
    return count;
}

void test_blossom_matching() {
    assert(cp::blossom_matching({}).empty());
    std::mt19937 rng(2163);
    for (std::size_t n = 1; n <= 11; ++n) {
        for (unsigned trial = 0; trial < 140; ++trial) {
            cp::AdjacencyList graph(n);
            for (std::size_t u = 0; u < n; ++u) {
                if (trial % 4 == 0) {
                    graph[u].push_back(u);
                }
                for (std::size_t v = u + 1; v < n; ++v) {
                    if (rng() % 7 < trial % 8) {
                        graph[u].push_back(v);
                        graph[v].push_back(u);
                        if (trial % 5 == 0) {
                            graph[u].push_back(v);
                            graph[v].push_back(u);
                        }
                    }
                }
                std::shuffle(graph[u].begin(), graph[u].end(), rng);
            }

            // Exact subset DP tries leaving the first vertex unmatched or pairing it.
            const auto states = std::size_t{1} << n;
            std::vector<std::size_t> best(states);
            for (std::size_t mask = 1; mask < best.size(); ++mask) {
                std::size_t u = 0;
                while ((mask & (std::size_t{1} << u)) == 0) {
                    ++u;
                }
                const auto remaining = mask ^ (std::size_t{1} << u);
                best[mask] = best[remaining];
                for (const auto v : graph[u]) {
                    const auto bit = std::size_t{1} << v;
                    if ((remaining & bit) != 0) {
                        best[mask] = std::max(best[mask], 1 + best[remaining ^ bit]);
                    }
                }
            }
            assert(check_matching(graph, cp::blossom_matching(graph)) == best.back());
        }
    }
}

void test_blossom_matching_at_scale() {
    constexpr std::size_t n = 500;
    cp::AdjacencyList complete(n);
    for (std::size_t u = 0; u < n; ++u) {
        for (std::size_t v = u + 1; v < n; ++v) {
            complete[u].push_back(v);
            complete[v].push_back(u);
        }
    }
    assert(check_matching(complete, cp::blossom_matching(complete)) == n / 2);

    cp::AdjacencyList odd_cycles(n);
    for (std::size_t u = 0; u < n; u += 4) {
        // The first pair is (u, u+1). Matching the other two requires
        // augmenting through the triangle (u, u+1, u+2).
        odd_cycles[u] = {u + 1, u + 2};
        odd_cycles[u + 1] = {u, u + 2, u + 3};
        odd_cycles[u + 2] = {u, u + 1};
        odd_cycles[u + 3] = {u + 1};
    }
    assert(check_matching(odd_cycles, cp::blossom_matching(odd_cycles)) == n / 2);
}

void test_gomory_hu_tree() {
    assert(cp::GomoryHuTree(0, {}).edges().empty());
    assert(cp::GomoryHuTree(1, {}).edges().empty());
    constexpr auto limit = std::numeric_limits<std::uint64_t>::max();
    assert(cp::GomoryHuTree(2, {{0, 1, limit}}).min_cut(0, 1) == limit);
    bool overflow = false;
    try {
        cp::GomoryHuTree tree(2, {{0, 1, limit}, {0, 1, 1}});
    } catch (const std::overflow_error&) {
        overflow = true;
    }
    assert(overflow);

    std::mt19937 rng(3246);
    for (std::size_t n = 2; n <= 8; ++n) {
        for (unsigned trial = 0; trial < 100; ++trial) {
            std::vector<cp::GomoryHuEdge> graph;
            const auto count = rng() % (n * n + 1);
            for (std::size_t i = 0; i < count; ++i) {
                graph.push_back({rng() % n, rng() % n, rng() % 12});
            }
            const cp::GomoryHuTree tree(n, graph);
            const auto& edges = tree.edges();
            assert(edges.size() == n - 1);

            // Enumerate every bipartition once per bit mask, independent of max flow.
            std::vector<std::uint64_t> cuts(std::size_t{1} << n);
            for (std::size_t mask = 0; mask < cuts.size(); ++mask) {
                for (const auto& [from, to, capacity] : graph) {
                    if (((mask >> from) ^ (mask >> to)) & 1) {
                        cuts[mask] += capacity;
                    }
                }
            }
            for (std::size_t u = 0; u < n; ++u) {
                for (std::size_t v = u + 1; v < n; ++v) {
                    auto expected = limit;
                    for (std::size_t mask = 0; mask < cuts.size(); ++mask) {
                        if (((mask >> u) ^ (mask >> v)) & 1) {
                            expected = std::min(expected, cuts[mask]);
                        }
                    }
                    assert(tree.min_cut(u, v) == expected && tree.min_cut(v, u) == expected);
                }
            }

            // Removing each tree edge must give a genuine cut of its reported capacity.
            for (const auto& edge : edges) {
                std::size_t side = std::size_t{1} << edge.from;
                for (std::size_t pass = 0; pass < n; ++pass) {
                    for (const auto& candidate : edges) {
                        if (&candidate != &edge) {
                            const auto ends = (std::size_t{1} << candidate.from) | (std::size_t{1} << candidate.to);
                            if ((side & ends) != 0) {
                                side |= ends;
                            }
                        }
                    }
                }
                assert((side & (std::size_t{1} << edge.to)) == 0);
                assert(cuts[side] == edge.capacity);
            }
        }
    }
}

void test_gomory_hu_tree_at_scale() {
    constexpr std::size_t n = 501, queries = 100'000;
    constexpr std::uint64_t capacity = 10'000;
    std::vector<cp::GomoryHuEdge> graph;
    for (std::size_t hub = 0; hub < 3; ++hub) {
        for (std::size_t leaf = 3; leaf < n; ++leaf) {
            graph.push_back({hub, leaf, capacity});
        }
        for (std::size_t other = 0; other < hub; ++other) {
            graph.push_back({hub, other, capacity});
            graph.push_back({hub + 3, other + 3, capacity});
        }
    }
    assert(graph.size() == 1'500);
    // Splitting the hubs cuts at least 500 edges. Keeping them together
    // exposes a leaf cut of size 3 or 5, attained by isolating one endpoint.
    const auto degree = [](std::size_t v) { return v < 3 ? 500 : (v < 6 ? 5 : 3); };
    const cp::GomoryHuTree tree(n, graph);
    for (std::size_t i = 0; i < queries; ++i) {
        const auto u = i % n, v = (u + 1 + i / n) % n;
        assert(tree.min_cut(u, v) == static_cast<std::uint64_t>(std::min(degree(u), degree(v))) * capacity);
    }
}

int main() {
    test_blossom_matching();
    test_blossom_matching_at_scale();
    test_gomory_hu_tree();
    test_gomory_hu_tree_at_scale();
}
