// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "graphs/shortest_paths.hpp"
#include "graphs/zero_one_bfs.hpp"
#include "mathematics/modular_matrix.hpp"
#include "strings/palindrome_lengths.hpp"
#include "strings/palindrome_radii.hpp"
#include "trees/rerooting.hpp"

namespace {

void test_palindrome_lengths() {
    assert(cp::palindrome_lengths("").empty());
    std::mt19937 random(193);
    for (int trial = 0; trial < 600; ++trial) {
        std::string text(random() % 100, '\0');
        const auto alphabet = trial % 2 ? 256 : 3;
        for (auto& c : text) {
            c = static_cast<char>(random() % alphabet);
        }
        auto radii = cp::palindrome_radii(text);
        auto lengths = cp::palindrome_lengths(text);
        assert(lengths.size() == (text.empty() ? 0 : 2*text.size()-1));
        for (std::size_t i = 0; i < text.size(); ++i) {
            assert(lengths[2*i] == 2*radii.odd[i]-1);
            if (i) {
                assert(lengths[2*i-1] == 2*radii.even[i]);
            }
        }
    }
}

void test_palindrome_radii() {
    const auto empty = cp::palindrome_radii("");
    assert(empty.odd.empty() && empty.even.empty());
    std::mt19937 random(51);
    for (int trial = 0; trial < 250; ++trial) {
        std::string text(random() % 100, '\0');
        for (auto& byte : text) {
            byte = static_cast<char>(random() % (trial % 2 == 0 ? 3 : 256));
        }
        const auto radii = cp::palindrome_radii(text);
        assert(radii.odd.size() == text.size() && radii.even.size() == text.size());
        for (std::size_t i = 0; i < text.size(); ++i) {
            std::size_t odd = 1, even = 0;
            while (odd <= i && i + odd < text.size() && text[i - odd] == text[i + odd]) {
                ++odd;
            }
            while (even < i && i + even < text.size() && text[i - even - 1] == text[i + even]) {
                ++even;
            }
            assert(radii.odd[i] == odd && radii.even[i] == even);
        }
    }
    const std::string same(500'000, 'a');
    const auto radii = cp::palindrome_radii(same);
    for (std::size_t i = 0; i < same.size(); ++i) {
        assert(radii.odd[i] == std::min(i + 1, same.size() - i));
        assert(radii.even[i] == std::min(i, same.size() - i));
    }
}

void test_zero_one_bfs() {
    std::mt19937 random(123);
    for (int trial = 0; trial < 200; ++trial) {
        const std::size_t n = 1 + random() % 80;
        std::vector<std::vector<cp::WeightedEdge>> edges(n);
        for (auto& outgoing : edges) {
            for (std::size_t k = random() % 9; k > 0; --k) {
                outgoing.push_back({random() % n, random() % 2});
            }
        }
        std::vector<int> visits(n);
        const auto start = random() % n;
        const auto expected = cp::shortest_paths(edges, start);
        const auto actual = cp::zero_one_bfs(n, start, [&](std::size_t u, const auto& emit) {
            ++visits[u];
            for (const auto& edge : edges[u]) {
                emit(edge.to, edge.weight);
            }
        });
        for (std::size_t u = 0; u < n; ++u) {
            assert(actual[u] == expected[u].value_or(cp::zero_one_unreachable));
            assert(visits[u] == (expected[u] ? 1 : 0));
        }
    }
    constexpr std::size_t n = 200'000;
    const auto line = cp::zero_one_bfs(n, 0, [](std::size_t u, const auto& emit) {
        if (u + 1 < n) {
            emit(u + 1, u % 2);
        }
    });
    assert(line.back() == (n - 1) / 2);
}

template<std::uint32_t Mod>
void test_matrix_against_reference() {
    using Matrix = cp::ModularMatrix<Mod>;
    std::mt19937 random(4222);
    for (int trial = 0; trial < 25; ++trial) {
        const std::size_t n = 1 + random() % 9;
        Matrix a(n), b(n);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                a(i, j) = random() % Mod;
                b(i, j) = trial == 0 ? Mod - 1 : random() % Mod;
            }
        }
        const auto naive = [n](const Matrix& first, const Matrix& second) {
            Matrix result(n);
            for (std::size_t i = 0; i < n; ++i) {
                for (std::size_t j = 0; j < n; ++j) {
                    for (std::size_t k = 0; k < n; ++k) {
                        result(i, j) = (result(i, j) + std::uint64_t{first(i, k)} * second(k, j)) % Mod;
                    }
                }
            }
            return result;
        };
        const auto same = [n](const Matrix& first, const Matrix& second) {
            for (std::size_t i = 0; i < n; ++i) {
                for (std::size_t j = 0; j < n; ++j) {
                    assert(first(i, j) == second(i, j));
                }
            }
        };
        same(a * b, naive(a, b));
        auto power = Matrix::identity(n);
        for (std::uint64_t exponent = 0; exponent <= 8; ++exponent) {
            same(a.pow(exponent), power);
            power = naive(power, a);
        }
    }
}

void test_modular_matrix() {
    test_matrix_against_reference<1>();
    test_matrix_against_reference<6>();
    test_matrix_against_reference<998'244'353>();
    test_matrix_against_reference<4'294'967'295>();
    assert(cp::ModularMatrix<17>(0).pow(13).size() == 0);
    cp::ModularMatrix<17> alternating(2);
    alternating(0, 1) = alternating(1, 0) = 1;
    assert(alternating.pow(1'000'000'000'000'000'000ULL)(0, 0) == 1);
    assert(alternating.pow(1'000'000'000'000'000'001ULL)(0, 1) == 1);
}

void test_rerooting() {
    using Edge = std::pair<std::size_t, std::size_t>;
    struct State {
        std::size_t count;
        std::uint64_t distance;
    };
    const auto run = [](std::size_t n, const std::vector<Edge>& edges) {
        return cp::reroot_tree(
            n, edges, State{0, 0},
            [](State a, State b) { return State{a.count + b.count, a.distance + b.distance}; },
            [](std::size_t, State a) { return State{a.count + 1, a.distance}; },
            [](State a, std::size_t, std::size_t) { return State{a.count, a.distance + a.count}; });
    };
    assert(run(0, {}).empty());
    std::mt19937 random(124);
    for (int trial = 0; trial < 120; ++trial) {
        const std::size_t n = 1 + random() % 22;
        std::vector<Edge> edges;
        for (std::size_t u = 1; u < n; ++u) {
            edges.emplace_back(u, random() % u);
        }
        std::shuffle(edges.begin(), edges.end(), random);
        std::vector<std::vector<std::size_t>> graph(n);
        for (const auto& [u, v] : edges) {
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
        const auto sums = run(n, edges);
        const auto orderings = cp::reroot_tree(
            n, edges, std::string{},
            [](const std::string& a, const std::string& b) { return a + b; },
            [](std::size_t u, const std::string& a) { return "[" + std::to_string(u) + a + "]"; },
            [](const std::string& a, std::size_t, std::size_t) { return a; });
        const auto naive = [&](const auto& self, std::size_t u, std::size_t parent,
                               std::uint64_t depth, std::uint64_t& sum) -> std::string {
            sum += depth;
            std::string value = "[" + std::to_string(u);
            for (const auto v : graph[u]) {
                if (v != parent) {
                    value += self(self, v, u, depth + 1, sum);
                }
            }
            return value + "]";
        };
        for (std::size_t root = 0; root < n; ++root) {
            std::uint64_t distance = 0;
            assert(orderings[root] == naive(naive, root, n, 0, distance));
            assert(sums[root].count == n && sums[root].distance == distance);
        }
    }
    constexpr std::uint64_t size = 100'000;
    std::vector<Edge> path;
    for (std::size_t i = 1; i < size; ++i) {
        path.emplace_back(i - 1, i);
    }
    const auto results = run(size, path);
    assert(results.front().distance == size * (size - 1) / 2);
    assert(results.back().distance == results.front().distance);
}

}  // namespace

int main() {
    test_palindrome_radii();
    test_palindrome_lengths();
    test_zero_one_bfs();
    test_modular_matrix();
    test_rerooting();
}
