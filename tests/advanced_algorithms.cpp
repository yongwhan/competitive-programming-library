// SPDX-License-Identifier: MIT
#include "graphs/bellman_ford.hpp"
#include "graphs/bipartite_right_matching.hpp"
#include "graphs/hopcroft_karp.hpp"
#include "strings/aho_corasick.hpp"
#include "trees/centroid_decomposition.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

void test_aho_corasick() {
    cp::AhoCorasick empty;
    empty.build();
    assert(empty.size() == 1 && empty.count_occurrences("abc")[0] == 4);

    std::mt19937 rng(1092);
    for (int trial = 0; trial < 120; ++trial) {
        cp::AhoCorasick automaton;
        std::vector<std::string> prefixes{""};
        std::string text(32, 'a');
        for (auto& letter : text) {
            letter += static_cast<char>(rng() % 3);
        }
        for (int i = 0; i < 18; ++i) {
            std::string pattern(1 + rng() % 8, 'a');
            for (auto& letter : pattern) {
                letter += static_cast<char>(rng() % 3);
            }
            for (std::size_t length = 1; length <= pattern.size(); ++length) {
                const auto prefix = pattern.substr(0, length);
                if (std::find(prefixes.begin(), prefixes.end(), prefix) == prefixes.end()) {
                    prefixes.push_back(prefix);
                }
            }
            const auto terminal = automaton.add(pattern);
            assert(terminal == std::find(prefixes.begin(), prefixes.end(), pattern) - prefixes.begin());
            assert(automaton.add(pattern) == terminal);
        }
        automaton.build();
        automaton.build();
        const auto counts = automaton.count_occurrences(text);
        assert(counts.size() == prefixes.size());
        for (std::size_t i = 1; i < prefixes.size(); ++i) {
            const auto& prefix = prefixes[i];
            std::size_t occurrences = 0;
            for (std::size_t start = 0; start + prefix.size() <= text.size(); ++start) {
                occurrences += text.compare(start, prefix.size(), prefix) == 0;
            }
            assert(counts[i] == occurrences);
            assert(prefixes[automaton.parent(static_cast<int>(i))] == prefix.substr(0, prefix.size() - 1));
            auto suffix = prefix.substr(1);
            auto match = std::find(prefixes.begin(), prefixes.end(), suffix);
            while (match == prefixes.end()) {
                suffix.erase(0, 1);
                match = std::find(prefixes.begin(), prefixes.end(), suffix);
            }
            assert(automaton.failure(static_cast<int>(i)) == match - prefixes.begin());
        }
    }
}

void test_aho_corasick_at_scale() {
    constexpr int length = 1'000'000;
    cp::AhoCorasick automaton;
    std::string text(length, 'a');
    const auto terminal = automaton.add(text);
    automaton.build();
    assert(terminal == length && automaton.size() == length + 1);
    assert(automaton.failure(terminal) == length - 1);
    text.push_back('a');
    const auto counts = automaton.count_occurrences(text);
    assert(counts[terminal] == 2 && counts[1] == text.size());
    assert(counts[0] == text.size() + 1);
}

void test_bellman_ford() {
    constexpr std::int64_t infinity = 1'000'000;
    std::mt19937 rng(771);
    for (std::size_t n = 1; n <= 8; ++n) {
        for (int trial = 0; trial < 80; ++trial) {
            std::vector<cp::BellmanFordEdge> edges;
            std::vector<std::vector<std::int64_t>> all(n, std::vector<std::int64_t>(n, infinity));
            for (std::size_t from = 0; from < n; ++from) {
                all[from][from] = 0;
                for (std::size_t to = 0; to < n; ++to) {
                    if (rng() % 4 == 0) {
                        const auto weight = static_cast<std::int64_t>(rng() % 17) - 6;
                        edges.push_back({from, to, weight});
                        all[from][to] = std::min(all[from][to], weight);
                    }
                }
            }
            for (std::size_t via = 0; via < n; ++via) {
                for (std::size_t from = 0; from < n; ++from) {
                    for (std::size_t to = 0; to < n; ++to) {
                        if (all[from][via] != infinity && all[via][to] != infinity) {
                            all[from][to] = std::min(all[from][to], all[from][via] + all[via][to]);
                        }
                    }
                }
            }
            const auto source = rng() % n;
            const auto result = cp::bellman_ford(n, edges, source);
            for (std::size_t to = 0; to < n; ++to) {
                bool unbounded = false;
                for (std::size_t via = 0; via < n; ++via) {
                    if (all[source][via] != infinity && all[via][via] < 0 && all[via][to] != infinity) {
                        unbounded = true;
                    }
                }
                assert(result.negative_infinite[to] == unbounded);
                if (unbounded || all[source][to] == infinity) {
                    assert(!result.distance[to]);
                } else {
                    assert(result.distance[to] == all[source][to]);
                }
            }
        }
    }

    const auto high = std::numeric_limits<std::int64_t>::max();
    const auto low = std::numeric_limits<std::int64_t>::min();
    assert(cp::bellman_ford(2, {{0, 1, high}}, 0).distance[1] == high);
    assert(cp::bellman_ford(2, {{0, 1, low}}, 0).distance[1] == low);
    for (const auto limit : {low, high}) {
        bool threw = false;
        try {
            cp::bellman_ford(3, {{0, 1, limit}, {1, 2, limit < 0 ? -1 : 1}}, 0);
        } catch (const std::overflow_error&) {
            threw = true;
        }
        assert(threw);
    }
}

void test_bellman_ford_at_scale() {
    constexpr std::size_t vertices = 1'000;
    std::vector<cp::BellmanFordEdge> edges;
    for (std::size_t to = vertices - 1; to > 0; --to) {
        edges.push_back({to - 1, to, -10'000});
    }
    for (std::size_t to = vertices - 1; to >= 2; --to) {
        edges.push_back({to - 2, to, 10'000});
    }
    edges.insert(edges.end(), {{0, 3, 10'000}, {0, 4, 10'000}, {0, 5, 10'000}});
    assert(edges.size() == 2'000);
    const auto result = cp::bellman_ford(vertices, edges, 0);
    for (std::size_t v = 0; v < vertices; ++v) {
        assert(!result.negative_infinite[v]);
        assert(result.distance[v] == -10'000 * static_cast<std::int64_t>(v));
    }
}

void test_bipartite_right_matching() {
    const cp::AdjacencyList g{{0,1},{0},{}};
    const auto [count,right] = cp::bipartite_right_matching(g,3);
    assert(count == 2 && (right == cp::Indices{1,0,3}));
    const auto [empty,unmatched] = cp::bipartite_right_matching({},1);
    assert(empty == 0 && (unmatched == cp::Indices{0}));
}

void test_hopcroft_karp() {
    std::mt19937 rng(883);
    for (std::size_t left_count = 0; left_count <= 7; ++left_count) {
        for (std::size_t right_count = 0; right_count <= 7; ++right_count) {
            for (int trial = 0; trial < 24; ++trial) {
                cp::AdjacencyList graph(left_count);
                std::vector<bool> masks(1u << right_count);
                masks[0] = true;
                for (auto& neighbors : graph) {
                    for (std::size_t right = 0; right < right_count; ++right) {
                        if (rng() % 3 == 0) {
                            neighbors.push_back(right);
                            if (rng() % 5 == 0) {
                                neighbors.push_back(right);
                            }
                        }
                    }
                    auto next = masks;
                    for (std::size_t mask = 0; mask < masks.size(); ++mask) {
                        if (masks[mask]) {
                            for (const auto right : neighbors) {
                                const auto bit = std::size_t{1} << right;
                                if ((mask & bit) == 0) {
                                    next[mask | bit] = true;
                                }
                            }
                        }
                    }
                    masks.swap(next);
                }
                std::size_t optimal = 0;
                for (std::size_t mask = 0; mask < masks.size(); ++mask) {
                    if (masks[mask]) {
                        std::size_t cardinality = 0;
                        for (auto bits = mask; bits != 0; bits &= bits - 1) {
                            ++cardinality;
                        }
                        optimal = std::max(optimal, cardinality);
                    }
                }

                const auto result = cp::hopcroft_karp(graph, right_count);
                assert(result.size == optimal);
                std::size_t matched = 0;
                for (std::size_t left = 0; left < left_count; ++left) {
                    const auto right = result.left_to_right[left];
                    if (right != right_count) {
                        assert(result.right_to_left[right] == left);
                        assert(std::find(graph[left].begin(), graph[left].end(), right) != graph[left].end());
                        ++matched;
                    }
                }
                assert(matched == optimal);

                const auto cover = cp::minimum_bipartite_vertex_cover(graph, right_count);
                assert(cover.left.size() + cover.right.size() == optimal);
                assert(std::is_sorted(cover.left.begin(), cover.left.end()));
                assert(std::is_sorted(cover.right.begin(), cover.right.end()));
                for (std::size_t left = 0; left < left_count; ++left) {
                    for (const auto right : graph[left]) {
                        assert(std::binary_search(cover.left.begin(), cover.left.end(), left)
                               || std::binary_search(cover.right.begin(), cover.right.end(), right));
                    }
                }
            }
        }
    }
}

void test_hopcroft_karp_at_scale() {
    constexpr std::size_t count = 100'000;
    cp::AdjacencyList graph(count);
    for (std::size_t left = 0; left + 1 < count; ++left) {
        graph[left] = {left, left + 1};
    }
    graph.back() = {0};
    const auto result = cp::hopcroft_karp(graph, count);
    assert(result.size == count);
    assert(result.left_to_right.back() == 0);
    for (std::size_t left = 0; left + 1 < count; ++left) {
        assert(result.left_to_right[left] == left + 1);
        assert(result.right_to_left[left + 1] == left);
    }
}

void test_centroid_decomposition() {
    std::mt19937 rng(1672);
    for (std::size_t n = 1; n <= 32; ++n) {
        for (int trial = 0; trial < 10; ++trial) {
            cp::AdjacencyList tree(n);
            for (std::size_t vertex = 1; vertex < n; ++vertex) {
                const auto parent = rng() % vertex;
                tree[parent].push_back(vertex);
                tree[vertex].push_back(parent);
            }
            std::vector<std::uint64_t> expected(n);
            for (std::size_t from = 0; from < n; ++from) {
                const auto distance = cp::breadth_first_distances(tree, from);
                for (std::size_t to = from + 1; to < n; ++to) {
                    ++expected[*distance[to]];
                }
            }
            for (std::size_t k = 0; k <= n; ++k) {
                assert(cp::count_tree_paths_at_distance(tree, k) == (k == n ? 0 : expected[k]));
            }
            for (int query = 0; query < 6; ++query) {
                auto lower = static_cast<std::size_t>(rng() % (n + 2));
                auto upper = static_cast<std::size_t>(rng() % (n + 2));
                if (lower > upper) std::swap(lower, upper);
                std::uint64_t pairs = 0;
                for (auto k = lower; k <= upper && k < n; ++k) pairs += expected[k];
                assert(cp::count_tree_paths_in_distance_range(tree, lower, upper) == pairs);
            }
            const auto parents = cp::centroid_decomposition(tree, [&](std::size_t centroid, const auto& removed) {
                assert(!removed[centroid]);
                std::vector<bool> visited = removed;
                visited[centroid] = true;
                std::size_t largest = 0, remaining = 1;
                for (const auto to : tree[centroid]) {
                    if (!visited[to]) {
                        std::vector<std::size_t> branch{to};
                        visited[to] = true;
                        for (std::size_t i = 0; i < branch.size(); ++i) {
                            for (const auto next : tree[branch[i]]) {
                                if (!visited[next]) {
                                    visited[next] = true;
                                    branch.push_back(next);
                                }
                            }
                        }
                        largest = std::max(largest, branch.size());
                        remaining += branch.size();
                    }
                }
                assert(largest <= remaining / 2);
            });
            assert(std::count(parents.begin(), parents.end(), n) == 1);
        }
    }
}

void test_centroid_decomposition_at_scale() {
    constexpr std::size_t n = 200'000;
    assert(cp::count_tree_paths_in_distance_range({}, 1, n) == 0);
    assert(cp::count_tree_paths_in_distance_range({{}}, 2, 1) == 0);
    {
        cp::AdjacencyList path(n);
        for (std::size_t vertex = 1; vertex < n; ++vertex) {
            path[vertex - 1].push_back(vertex);
            path[vertex].push_back(vertex - 1);
        }
        assert(cp::count_tree_paths_at_distance(path, n / 2) == n / 2);
        constexpr std::uint64_t half = n / 2;
        assert(cp::count_tree_paths_in_distance_range(path, half, n) == half * (half + 1) / 2);
    }
    {
        cp::AdjacencyList star(n);
        for (std::size_t vertex = 1; vertex < n; ++vertex) {
            star[0].push_back(vertex);
            star[vertex].push_back(0);
        }
        assert(cp::count_tree_paths_at_distance(star, 2) == std::uint64_t{n - 1} * (n - 2) / 2);
        assert(cp::count_tree_paths_in_distance_range(star, 0, n) == std::uint64_t{n} * (n - 1) / 2);
    }
}

int main() {
    test_aho_corasick();
    test_aho_corasick_at_scale();
    test_bellman_ford();
    test_bellman_ford_at_scale();
    test_bipartite_right_matching();
    test_hopcroft_karp();
    test_hopcroft_karp_at_scale();
    test_centroid_decomposition();
    test_centroid_decomposition_at_scale();
}
