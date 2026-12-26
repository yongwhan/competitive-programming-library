// SPDX-License-Identifier: MIT
#include "data-structures/implicit_treap.hpp"
#include "data-structures/lazy_action.hpp"
#include "trees/link_cut_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <random>
#include <string>
#include <utility>
#include <vector>

// Default specializations can still be explicitly instantiated.
template class cp::ImplicitTreap<int, std::plus<int>>;
template class cp::LinkCutTree<int, std::plus<int>>;

struct Affine {
    std::uint64_t multiplier, offset;
};

template <std::uint64_t Modulus>
Affine compose_affine(const Affine& newer, const Affine& older) {
    return {newer.multiplier * older.multiplier % Modulus,
            (newer.multiplier * older.offset + newer.offset) % Modulus};
}

template <std::uint64_t Modulus>
std::uint64_t sum_affine(const Affine& action, std::uint64_t value, std::size_t count) {
    return (action.multiplier * value + action.offset * count) % Modulus;
}

std::string map_letters(const Affine& action, std::string value, std::size_t count) {
    assert(value.size() == count);
    for (auto& letter : value) {
        const auto index = static_cast<std::uint64_t>(letter - 'a');
        letter = static_cast<char>('a' + sum_affine<26>(action, index, 1));
    }
    return value;
}

void test_lazy_treap() {
    const auto updates = cp::make_lazy_action<Affine>(map_letters, compose_affine<26>);
    const auto text = [](const std::vector<std::string>& values, std::size_t begin, std::size_t end) {
        std::string result;
        for (auto i = begin; i < end; ++i) {
            result += values[i];
        }
        return result;
    };
    std::mt19937 rng(305);
    for (int trial = 0; trial < 24; ++trial) {
        std::vector<std::string> oracle(21, "a");
        cp::ImplicitTreap sequence(oracle, std::string{}, std::plus<>{}, updates);
        for (int operation = 0; operation < 450; ++operation) {
            const auto begin = rng() % (oracle.size() + 1);
            const auto end = begin + rng() % (oracle.size() - begin + 1);
            const auto first = oracle.begin() + static_cast<std::ptrdiff_t>(begin);
            const auto last = oracle.begin() + static_cast<std::ptrdiff_t>(end);
            switch (rng() % 8) {
                case 0:
                case 1: {
                    const Affine action{rng() % 9, rng() % 26};
                    sequence.apply(begin, end, action);
                    for (auto it = first; it != last; ++it) {
                        *it = map_letters(action, *it, 1);
                    }
                    break;
                }
                case 2:
                    sequence.reverse(begin, end);
                    std::reverse(first, last);
                    break;
                case 3:
                    sequence.insert(begin, "b");
                    oracle.insert(first, "b");
                    break;
                case 4:
                    if (begin != oracle.size()) {
                        sequence.erase(begin);
                        oracle.erase(first);
                    }
                    break;
                case 5: {
                    auto suffix = sequence.split(begin);
                    suffix.merge(std::move(sequence));
                    sequence = std::move(suffix);
                    std::rotate(oracle.begin(), first, oracle.end());
                    break;
                }
                case 6: {
                    const auto expected = text(oracle, begin, end);
                    assert(sequence.fold(begin, end) == expected);
                    break;
                }
                case 7: {
                    auto copy = sequence;
                    copy.apply(0, copy.size(), {0, 25});
                    assert(copy.fold(0, copy.size()) == std::string(oracle.size(), 'z'));
                    break;
                }
            }
            assert(sequence.fold(0, sequence.size()) == text(oracle, 0, oracle.size()));
        }
        assert(sequence.to_vector() == oracle);

        // A cross-arena merge imports the values after applying pending tags.
        auto copy = sequence;
        copy.apply(0, copy.size(), {0, 2});
        sequence.merge(std::move(copy));
        assert(sequence.fold(0, sequence.size()) ==
               text(oracle, 0, oracle.size()) + std::string(oracle.size(), 'c'));
    }
}

void test_lazy_treap_at_scale() {
    constexpr std::size_t n = 500'000, queries = 500'000;
    constexpr std::uint64_t modulus = 998244353;
    const auto updates = cp::make_lazy_action<Affine>(sum_affine<modulus>, compose_affine<modulus>);
    const auto sum = [](auto a, auto b) { return (a + b) % modulus; };
    cp::ImplicitTreap sequence(std::vector<std::uint64_t>(n, 1), std::uint64_t{0}, sum, updates);
    std::uint64_t left = 1, right = 1;
    for (std::size_t round = 0; round < queries / 5; ++round) {
        const Affine all{3, round % 97};
        const Affine half{round % 11, 19};
        sequence.apply(0, n, all);
        sequence.apply(n / 2, n, half);
        sequence.reverse(0, n);
        left = sum_affine<modulus>(all, left, 1);
        right = sum_affine<modulus>(half, sum_affine<modulus>(all, right, 1), 1);
        std::swap(left, right);
        assert(sequence.fold(0, n / 2) == left * (n / 2) % modulus);
        assert(sequence.fold(n / 2, n) == right * (n / 2) % modulus);
    }
}

void test_lazy_link_cut() {
    const auto updates = cp::make_lazy_action<Affine>(map_letters, compose_affine<26>);
    std::mt19937 rng(815);
    for (std::size_t n = 1; n <= 19; ++n) {
        std::vector<std::string> values(n, "a");
        cp::LinkCutTree forest(values, std::string{}, std::plus<>{}, updates);
        std::vector<std::vector<std::size_t>> adjacency(n);
        for (std::size_t v = 1; v < n; ++v) {
            assert(forest.link(v - 1, v));
            adjacency[v - 1].push_back(v);
            adjacency[v].push_back(v - 1);
        }
        const auto path_to = [&](std::size_t from, std::size_t to) {
            std::vector<std::size_t> parent(n, n), queue{from}, path;
            parent[from] = from;
            for (std::size_t i = 0; i < queue.size(); ++i) {
                for (const auto next : adjacency[queue[i]]) {
                    if (parent[next] == n) {
                        parent[next] = queue[i];
                        queue.push_back(next);
                    }
                }
            }
            if (parent[to] != n) {
                for (auto v = to; v != from; v = parent[v]) {
                    path.push_back(v);
                }
                path.push_back(from);
                std::reverse(path.begin(), path.end());
            }
            return path;
        };
        for (int operation = 0; operation < 540; ++operation) {
            const auto u = rng() % n;
            auto v = rng() % n;
            const auto path = path_to(u, v);
            switch (rng() % 7) {
                case 0:
                case 1: {
                    const auto root = forest.root(u);
                    const Affine action{rng() % 11, rng() % 26};
                    assert(forest.apply_path(u, v, action) == !path.empty());
                    assert(forest.root(u) == root);
                    for (const auto vertex : path) {
                        values[vertex] = map_letters(action, values[vertex], 1);
                    }
                    break;
                }
                case 2: {
                    if (!adjacency[u].empty() && rng() % 2 == 0) {
                        v = adjacency[u][rng() % adjacency[u].size()];
                    }
                    const auto it = std::find(adjacency[u].begin(), adjacency[u].end(), v);
                    const bool adjacent = it != adjacency[u].end();
                    assert(forest.cut(u, v) == adjacent);
                    if (adjacent) {
                        adjacency[u].erase(it);
                        adjacency[v].erase(std::find(adjacency[v].begin(), adjacency[v].end(), u));
                    }
                    break;
                }
                case 3:
                    assert(forest.link(u, v) == path.empty());
                    if (path.empty()) {
                        adjacency[u].push_back(v);
                        adjacency[v].push_back(u);
                    }
                    break;
                case 4:
                    forest.reroot(u);
                    assert(forest.root(u) == u);
                    break;
                case 5:
                    values[u] = static_cast<char>('a' + rng() % 26);
                    forest.set(u, values[u]);
                    break;
                case 6: {
                    std::string expected;
                    for (const auto vertex : path) {
                        expected += values[vertex];
                    }
                    const auto forward = forest.path_fold(u, v);
                    const auto backward = forest.path_fold(v, u);
                    assert(forward.has_value() == !path.empty());
                    assert(backward.has_value() == !path.empty());
                    if (forward) {
                        assert(*forward == expected);
                        std::reverse(expected.begin(), expected.end());
                        assert(*backward == expected);
                    }
                    break;
                }
            }
        }
        for (std::size_t v = 0; v < n; ++v) {
            assert(forest.path_fold(v, v) == values[v]);
        }
    }
}

void test_lazy_link_cut_at_scale() {
    constexpr std::size_t n = 100'000, queries = 100'000;
    constexpr std::uint64_t modulus = 51061;
    const auto updates = cp::make_lazy_action<Affine>(sum_affine<modulus>, compose_affine<modulus>);
    const auto sum = [](auto a, auto b) { return (a + b) % modulus; };
    cp::LinkCutTree forest(std::vector<std::uint64_t>(n, 1), std::uint64_t{0}, sum, updates);
    for (std::size_t v = 1; v < n; ++v) {
        assert(forest.link(v - 1, v));
    }
    auto near = std::size_t{1}, far = n - 1;
    std::uint64_t endpoint = 1, rest = 1;
    for (std::size_t round = 0; round < queries / 5; ++round) {
        assert(forest.apply_path(0, far, {1, 3}));
        assert(forest.apply_path(far, near, {2, 0}));
        endpoint = (endpoint + 3) % modulus;
        rest = 2 * (rest + 3) % modulus;
        assert(forest.cut(0, near));
        assert(forest.link(0, far));
        std::swap(near, far);
        assert(forest.path_fold(0, far) == (endpoint + (n - 1) * rest) % modulus);
    }
}

int main() {
    test_lazy_treap();
    test_lazy_treap_at_scale();
    test_lazy_link_cut();
    test_lazy_link_cut_at_scale();
}
