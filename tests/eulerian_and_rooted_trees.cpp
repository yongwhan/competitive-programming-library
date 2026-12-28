// SPDX-License-Identifier: MIT
#include "graphs/eulerian_trail.hpp"
#include "graphs/eulerian_walk.hpp"
#include "graphs/undirected_euler_vertices.hpp"
#include "trees/link_cut_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

using TestEdges = std::vector<std::pair<std::size_t, std::size_t>>;

void check_trail(const TestEdges& edges, cp::EulerianKind kind, const cp::EulerianTrail& trail) {
    assert(trail.edges.size() == edges.size() && trail.vertices.size() == edges.size() + 1);
    std::vector<bool> used(edges.size());
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto index = trail.edges[i];
        assert(index < edges.size() && !used[index]);
        used[index] = true;
        const auto [from, to] = edges[index];
        const auto u = trail.vertices[i], v = trail.vertices[i + 1];
        assert((from == u && to == v) ||
               (kind == cp::EulerianKind::undirected && to == u && from == v));
    }
}

void test_eulerian_trail() {
    assert(!cp::eulerian_trail(0, {}, cp::EulerianKind::directed));
    assert(!cp::eulerian_trail(1, {}, cp::EulerianKind::undirected, 1));
    std::mt19937 rng(285);
    for (std::size_t n = 1; n <= 6; ++n) {
        for (int trial = 0; trial < 100; ++trial) {
            TestEdges edges;
            const auto m = rng() % 8;
            for (std::size_t i = 0; i < m; ++i) {
                edges.emplace_back(rng() % n, rng() % n);
            }
            for (const auto kind : {cp::EulerianKind::directed, cp::EulerianKind::undirected}) {
                cp::EulerAdjacency adjacency(n);
                for (std::size_t i = 0; i < m; ++i) {
                    auto [u,v] = edges[i];
                    adjacency[u].emplace_back(v,i);
                    if (kind == cp::EulerianKind::undirected) adjacency[v].emplace_back(u,i);
                }
                const auto brute = [&](auto&& self, std::size_t at, std::size_t mask) -> bool {
                    if (mask == (std::size_t{1} << m) - 1) {
                        return true;
                    }
                    for (std::size_t i = 0; i < m; ++i) {
                        const auto bit = std::size_t{1} << i;
                        if ((mask & bit) != 0) {
                            continue;
                        }
                        const auto [u, v] = edges[i];
                        if (u == at && self(self, v, mask | bit)) {
                            return true;
                        }
                        if (kind == cp::EulerianKind::undirected && u != v && v == at &&
                            self(self, u, mask | bit)) {
                            return true;
                        }
                    }
                    return false;
                };
                bool possible = false;
                for (std::size_t start = 0; start < n; ++start) {
                    const bool expected = brute(brute, start, 0);
                    possible = possible || expected;
                    const auto walk = cp::eulerian_walk(adjacency,m,start);
                    assert(walk.has_value() == expected);
                    if (walk) {
                        assert(walk->vertices.front() == start);
                        check_trail(edges,kind,*walk);
                    }
                    if (kind == cp::EulerianKind::undirected) {
                        const auto vertices = cp::undirected_euler_vertices(adjacency,m,start);
                        assert(vertices.empty() == !expected);
                        if (walk) {
                            assert(vertices == walk->vertices);
                        }
                    }
                    const auto trail = cp::eulerian_trail(n, edges, kind, start);
                    assert(trail.has_value() == expected);
                    if (trail) {
                        assert(trail->vertices.front() == start);
                        check_trail(edges, kind, *trail);
                    }
                }
                const auto trail = cp::eulerian_trail(n, edges, kind);
                assert(trail.has_value() == possible);
                if (trail) {
                    check_trail(edges, kind, *trail);
                }
            }
        }
    }
}

void test_eulerian_trail_at_scale() {
    constexpr std::size_t n = 200'000;
    TestEdges cycle;
    cycle.reserve(n);
    for (std::size_t v = 0; v < n; ++v) {
        cycle.emplace_back(v, (v + 1) % n);
    }
    for (const auto kind : {cp::EulerianKind::directed, cp::EulerianKind::undirected}) {
        const auto trail = cp::eulerian_trail(n, cycle, kind, n / 2);
        assert(trail && trail->vertices.front() == n / 2 && trail->vertices.back() == n / 2);
        check_trail(cycle, kind, *trail);
    }
    std::swap(cycle[n / 2 - 1].second, cycle.back().second);
    assert(!cp::eulerian_trail(n, cycle, cp::EulerianKind::directed));
    assert(!cp::eulerian_trail(n, cycle, cp::EulerianKind::undirected));
}

void test_rooted_link_cut_tree() {
    using Vertex = std::optional<std::size_t>;
    std::mt19937 rng(761);
    for (int trial = 0; trial < 25; ++trial) {
        std::vector<std::string> values(9, "a");
        std::vector<Vertex> parent(values.size());
        cp::LinkCutTree tree(values, std::string{}, std::plus<>{});
        const auto ancestors = [&](std::size_t u) {
            std::vector<std::size_t> path{u};
            while (parent[path.back()]) {
                path.push_back(*parent[path.back()]);
            }
            return path;
        };
        const auto reroot = [&](std::size_t u) {
            Vertex previous;
            for (Vertex at = u; at; ) {
                const auto next = parent[*at];
                parent[*at] = previous;
                previous = at;
                at = next;
            }
        };
        for (int i = 0; i < 900; ++i) {
            const auto u = rng() % values.size(), v = rng() % values.size();
            auto up = ancestors(u);
            auto vp = ancestors(v);
            const bool connected = up.back() == vp.back();
            Vertex lca;
            while (!up.empty() && !vp.empty() && up.back() == vp.back()) {
                lca = up.back();
                up.pop_back();
                vp.pop_back();
            }

            switch (rng() % 9) {
                case 0: {
                    const auto child = rng() % 2 == 0 ? ancestors(u).back() : u;
                    const bool expected = !parent[child] && child != ancestors(v).back();
                    assert(tree.link_root(child, v) == expected);
                    if (expected) {
                        parent[child] = v;
                    }
                    break;
                }
                case 1:
                    assert(tree.cut_parent(u) == parent[u].has_value());
                    parent[u].reset();
                    break;
                case 2:
                    tree.reroot(u);
                    reroot(u);
                    break;
                case 3:
                    assert(tree.lca(u, v) == lca);
                    assert(tree.is_ancestor(u, v) == (lca == u));
                    break;
                case 4: {
                    const auto actual = tree.path_fold(u, v);
                    assert(actual.has_value() == connected);
                    if (lca) {
                        std::string expected;
                        for (const auto x : up) {
                            expected += values[x];
                        }
                        expected += values[*lca];
                        for (auto it = vp.rbegin(); it != vp.rend(); ++it) {
                            expected += values[*it];
                        }
                        assert(actual == expected);
                    }
                    break;
                }
                case 5:
                    values[u] = static_cast<char>('a' + rng() % 26);
                    tree.set(u, values[u]);
                    break;
                case 6:
                    if (values.size() < 40) {
                        assert(tree.add_vertex("z") == values.size());
                        values.push_back("z");
                        parent.emplace_back();
                    }
                    break;
                case 7:
                    assert(tree.link(u, v) == !connected);
                    if (!connected) {
                        reroot(u);
                        parent[u] = v;
                    }
                    break;
                case 8: {
                    const bool adjacent = parent[u] == v || parent[v] == u;
                    assert(tree.cut(u, v) == adjacent);
                    if (adjacent) {
                        reroot(u);
                        parent[v].reset();
                    }
                    break;
                }
            }
            assert(tree.size() == values.size());
            assert(tree.root(u) == ancestors(u).back() && tree.parent(u) == parent[u]);
            assert(tree.root(v) == ancestors(v).back() && tree.parent(v) == parent[v]);
            assert(tree.connected(u, v) == (ancestors(u).back() == ancestors(v).back()));
        }
    }
}

void test_rooted_link_cut_tree_at_scale() {
    constexpr std::size_t n = 100'000, queries = 100'000, chain = 60'000;
    cp::LinkCutTree tree(std::vector<int>(n / 2, 1), 0, std::plus<>{});
    for (std::size_t v = n / 2; v < n; ++v) {
        assert(tree.add_vertex(1) == v);
    }
    for (std::size_t v = 1; v < chain; ++v) {
        assert(tree.link_root(v, v - 1));
    }
    assert(tree.lca(0, chain - 1) == 0);
    for (std::size_t round = 0; round < (queries - chain) / 4; ++round) {
        const auto anchor = round % 2 == 0 ? chain : 0;
        assert(tree.cut_parent(1));
        assert(tree.link_root(1, anchor));
        assert(tree.lca(anchor, chain - 1) == anchor);
        assert(tree.lca(chain / 2, chain - 1) == chain / 2);
    }
}

int main() {
    test_eulerian_trail();
    test_eulerian_trail_at_scale();
    test_rooted_link_cut_tree();
    test_rooted_link_cut_tree_at_scale();
}
