// SPDX-License-Identifier: MIT

#include "graphs/biconnectivity.hpp"
#include "graphs/vertex_biconnected_blocks.hpp"
#include "graphs/vertex_blocks.hpp"
#include "trees/heavy_light.hpp"
#include "trees/heavy_path_layout.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <utility>
#include <vector>

using Edge = std::pair<std::size_t, std::size_t>;

std::vector<std::size_t> expand(const cp::HeavyLight& paths, const std::vector<cp::HeavyLight::Segment>& parts) {
    std::vector<std::size_t> result;
    for (const auto& part : parts) {
        assert(part.begin < part.end);
        for (auto i = part.begin; i < part.end; ++i) {
            const auto position = part.reversed ? part.end - 1 - (i - part.begin) : i;
            result.push_back(paths.vertex_at(position));
        }
    }
    return result;
}

void test_heavy_light() {
    std::mt19937 rng(981);
    for (std::size_t n = 1; n <= 45; ++n) {
        cp::AdjacencyList tree(n);
        for (std::size_t i = 1; i < n; ++i) {
            const auto parent = rng() % i;
            tree[i].push_back(parent);
            tree[parent].push_back(i);
        }
        auto root = rng() % n;
        std::vector<std::size_t> parent(n, n), depth(n);
        std::vector<std::size_t> order{root};
        parent[root] = root;
        for (std::size_t i = 0; i < n; ++i) {
            const auto vertex = order[i];
            for (const auto to : tree[vertex]) {
                if (parent[to] == n) {
                    parent[to] = vertex;
                    depth[to] = depth[vertex] + 1;
                    order.push_back(to);
                }
            }
        }
        const cp::HeavyLight paths(tree, root);
        const cp::HeavyPathLayout layout(tree, root);
        for (std::size_t a = 0; a < n; ++a) {
            assert(paths.vertex_at(paths.position(a)) == a);
            assert(layout.parent(a) == parent[a]);
            const auto [begin, end] = paths.subtree(a);
            for (std::size_t b = 0; b < n; ++b) {
                auto up = a;
                auto down = b;
                std::vector<std::size_t> prefix;
                std::vector<std::size_t> suffix;
                while (up != down) {
                    if (depth[up] >= depth[down]) {
                        prefix.push_back(up);
                        up = parent[up];
                    } else {
                        suffix.push_back(down);
                        down = parent[down];
                    }
                }
                assert(paths.lca(a, b) == up);
                const auto position = paths.position(b);
                assert((begin <= position && position < end) == (up == a));
                auto edges = prefix;
                edges.insert(edges.end(), suffix.rbegin(), suffix.rend());
                assert(expand(paths, paths.path(a, b, true)) == edges);
                prefix.push_back(up);
                prefix.insert(prefix.end(), suffix.rbegin(), suffix.rend());
                assert(expand(paths, paths.path(a, b)) == prefix);
                for (const bool edge_mode : {false,true}) {
                    std::vector<std::size_t> ranges;
                    layout.for_each_range(a,b,edge_mode,[&](auto l, auto r) {
                        for (auto i = l; i < r; ++i) ranges.push_back(layout.vertex_at(i));
                    });
                    auto expected = edge_mode ? edges : prefix;
                    std::sort(ranges.begin(),ranges.end());
                    std::sort(expected.begin(),expected.end());
                    assert(ranges == expected);
                }
            }
        }
    }
}

// Small-graph oracle using plain reachability with an optional vertex or edge removed.
std::vector<std::size_t> component_labels(std::size_t n, const std::vector<Edge>& edges,
                                          std::size_t removed_vertex, std::size_t removed_edge) {
    std::vector<std::size_t> labels(n, n);
    for (std::size_t root = 0; root < n; ++root) {
        if (root == removed_vertex || labels[root] != n) {
            continue;
        }
        std::vector<std::size_t> pending{root};
        labels[root] = root;
        for (std::size_t i = 0; i < pending.size(); ++i) {
            const auto vertex = pending[i];
            for (std::size_t edge = 0; edge < edges.size(); ++edge) {
                const auto [a, b] = edges[edge];
                if (edge == removed_edge || (a != vertex && b != vertex)) {
                    continue;
                }
                const auto other = a == vertex ? b : a;
                if (other != removed_vertex && labels[other] == n) {
                    labels[other] = root;
                    pending.push_back(other);
                }
            }
        }
    }
    return labels;
}

unsigned flood(unsigned allowed, const std::vector<unsigned>& incident) {
    if (allowed == 0) {
        return 0;
    }
    unsigned reached = allowed & (0u - allowed);
    for (;;) {
        auto expanded = reached;
        for (std::size_t i = 0; i < incident.size(); ++i) {
            if ((reached & (1u << i)) != 0) {
                expanded |= incident[i] & allowed;
            }
        }
        if (expanded == reached) {
            return reached;
        }
        reached = expanded;
    }
}

void check_biconnectivity(std::size_t n, const std::vector<Edge>& edges) {
    const auto actual = cp::biconnectivity(n, edges);
    const auto normal = component_labels(n, edges, n, edges.size());
    for (std::size_t removed = 0; removed < n; ++removed) {
        const auto split = component_labels(n, edges, removed, edges.size());
        bool separates = false;
        for (std::size_t a = 0; a < n; ++a) {
            for (std::size_t b = 0; b < n; ++b) {
                separates |= a != removed && b != removed && normal[a] == normal[b] && split[a] != split[b];
            }
        }
        assert(actual.articulation[removed] == separates);
    }
    std::vector<std::size_t> group_of(n, n);
    for (std::size_t i = 0; i < actual.edge_components.size(); ++i) {
        for (const auto vertex : actual.edge_components[i]) {
            assert(group_of[vertex] == n);
            group_of[vertex] = i;
        }
    }
    std::vector<std::vector<std::size_t>> without_edge;
    for (std::size_t edge = 0; edge < edges.size(); ++edge) {
        without_edge.push_back(component_labels(n, edges, n, edge));
        const auto [a, b] = edges[edge];
        assert(actual.bridge[edge] == (without_edge.back()[a] != without_edge.back()[b]));
    }
    for (std::size_t a = 0; a < n; ++a) {
        assert(group_of[a] < actual.edge_components.size());
        for (std::size_t b = 0; b < n; ++b) {
            const bool inseparable = std::all_of(without_edge.begin(), without_edge.end(), [&](const auto& labels) {
                return labels[a] == labels[b];
            });
            assert((group_of[a] == group_of[b]) == (inseparable && normal[a] == normal[b]));
        }
    }

    // Enumerate vertex subsets and retain maximal induced subgraphs that survive any one deletion.
    std::vector<unsigned> incident(n);
    for (const auto& [a, b] : edges) {
        incident[a] |= 1u << b;
        incident[b] |= 1u << a;
    }
    std::vector<unsigned> valid;
    for (unsigned mask = 1; mask < (1u << n); ++mask) {
        if (flood(mask, incident) != mask) {
            continue;
        }
        bool connected = true;
        for (std::size_t i = 0; i < n; ++i) {
            const auto remaining = mask & ~(1u << i);
            connected &= flood(remaining, incident) == remaining;
        }
        if (connected) {
            valid.push_back(mask);
        }
    }
    std::vector<unsigned> expected;
    for (const auto mask : valid) {
        if (std::none_of(valid.begin(), valid.end(), [&](unsigned other) {
                return mask != other && (mask & other) == mask;
            })) {
            expected.push_back(mask);
        }
    }
    std::vector<unsigned> observed;
    for (const auto& block : actual.vertex_blocks) {
        unsigned mask = 0;
        for (const auto vertex : block) {
            assert((mask & (1u << vertex)) == 0);
            mask |= 1u << vertex;
        }
        observed.push_back(mask);
    }
    std::sort(observed.begin(), observed.end());
    assert(observed == expected);
}

void test_vertex_blocks() {
    using Arc = std::pair<std::size_t,std::size_t>;
    const std::vector<std::vector<Arc>> graph{
        {{1,0},{1,1}}, {{0,0},{0,1},{2,2}}, {{1,2}}, {}
    };
    auto blocks = cp::vertex_blocks(graph);
    for (auto& block : blocks) {
        std::sort(block.begin(),block.end());
    }
    std::sort(blocks.begin(),blocks.end());
    assert((blocks == std::vector<cp::Indices>{{0,1},{1,2},{3}}));
    std::vector<bool> bridges(3,true);
    cp::vertex_biconnected_blocks(graph,&bridges);
    assert((bridges == std::vector<bool>{false,false,true}));
}

void test_biconnectivity() {
    check_biconnectivity(0, {});
    std::vector<Edge> possible;
    for (std::size_t a = 0; a < 5; ++a) {
        for (auto b = a + 1; b < 5; ++b) {
            possible.emplace_back(a, b);
        }
    }
    for (unsigned mask = 0; mask < (1u << possible.size()); ++mask) {
        std::vector<Edge> edges;
        for (std::size_t i = 0; i < possible.size(); ++i) {
            if ((mask & (1u << i)) != 0) {
                edges.push_back(possible[i]);
            }
        }
        check_biconnectivity(5, edges);
    }
    std::mt19937 rng(427);
    for (int trial = 0; trial < 100; ++trial) {
        std::vector<Edge> edges;
        const auto count = rng() % 16;
        for (std::size_t i = 0; i < count; ++i) {
            edges.emplace_back(rng() % 6, rng() % 6);
        }
        check_biconnectivity(6, edges);
    }
}

void test_long_chain() {
    constexpr std::size_t count = 200'000;
    cp::AdjacencyList tree(count);
    std::vector<Edge> edges;
    edges.reserve(count - 1);
    for (std::size_t i = 1; i < count; ++i) {
        tree[i - 1].push_back(i);
        tree[i].push_back(i - 1);
        edges.emplace_back(i - 1, i);
    }
    const cp::HeavyLight paths(tree, 0);
    const auto parts = paths.path(count - 1, 0, true);
    assert(parts.size() == 1 && parts[0].begin == 1 && parts[0].end == count && parts[0].reversed);
    const auto blocks = cp::biconnectivity(count, edges);
    assert(blocks.vertex_blocks.size() == count - 1);
    assert(blocks.edge_components.size() == count);
    assert(std::all_of(blocks.bridge.begin(), blocks.bridge.end(), [](bool flag) { return flag; }));
}

int main() {
    test_heavy_light();
    test_biconnectivity();
    test_vertex_blocks();
    test_long_chain();
}
