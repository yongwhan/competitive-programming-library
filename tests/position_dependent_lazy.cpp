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

using Number = std::int64_t;

struct Progression {
    Number first, step;
};

Number progression_sum(Number first, Number step, Number length) {
    return length * first + step * (length * (length - 1) / 2);
}

auto sum_updates() {
    return cp::make_position_dependent_lazy_action<Progression>(
        [](Progression tag, Number sum, std::size_t length) {
            return sum + progression_sum(tag.first, tag.step, static_cast<Number>(length));
        },
        [](Progression newer, Progression older) {
            return Progression{newer.first + older.first, newer.step + older.step};
        },
        [](Progression tag, std::size_t offset) {
            return Progression{tag.first + static_cast<Number>(offset) * tag.step, tag.step};
        },
        [](Progression tag, std::size_t length) {
            return Progression{tag.first + (static_cast<Number>(length) - 1) * tag.step, -tag.step};
        });
}

// Multiplication and position-dependent addition on ordered string folds.
// Composition and reversal both affect the results.
struct LetterAction {
    int scale, first, step;
};

char change_letter(char letter, LetterAction tag, int offset) {
    const auto residue = (tag.scale * (letter - 'a') + tag.first + offset * tag.step) % 26;
    return static_cast<char>('a' + (residue + 26) % 26);
}

auto letter_updates() {
    return cp::make_position_dependent_lazy_action<LetterAction>(
        [](LetterAction tag, std::string fold, std::size_t length) {
            assert(fold.size() == length);
            for (std::size_t offset = 0; offset < length; ++offset) {
                fold[offset] = change_letter(fold[offset], tag, static_cast<int>(offset));
            }
            return fold;
        },
        [](LetterAction newer, LetterAction older) {
            return LetterAction{newer.scale * older.scale % 26,
                                (newer.scale * older.first + newer.first) % 26,
                                (newer.scale * older.step + newer.step) % 26};
        },
        [](LetterAction tag, std::size_t offset) {
            tag.first = (tag.first + static_cast<int>(offset) * tag.step) % 26;
            return tag;
        },
        [](LetterAction tag, std::size_t length) {
            tag.first = (tag.first + (static_cast<int>(length) - 1) * tag.step) % 26;
            tag.step = -tag.step;
            return tag;
        });
}

LetterAction random_action(std::mt19937& random) {
    return {static_cast<int>(random() % 5), static_cast<int>(random() % 9) - 4,
            static_cast<int>(random() % 13) - 6};
}

void test_position_dependent_treap() {
    std::mt19937 random(1029);
    for (int trial = 0; trial < 24; ++trial) {
        std::string expected(18, 'a');
        cp::ImplicitTreap sequence(std::vector<std::string>(18, "a"), std::string{}, std::plus<>{},
                                  letter_updates());
        for (int operation = 0; operation < 420; ++operation) {
            const auto begin = random() % (expected.size() + 1);
            const auto end = begin + random() % (expected.size() - begin + 1);
            switch (random() % 7) {
                case 0:
                case 1: {
                    const auto action = random_action(random);
                    sequence.apply(begin, end, action);
                    for (auto i = begin; i < end; ++i) {
                        expected[i] = change_letter(expected[i], action, static_cast<int>(i - begin));
                    }
                    break;
                }
                case 2:
                    sequence.reverse(begin, end);
                    std::reverse(expected.begin() + begin, expected.begin() + end);
                    break;
                case 3: {
                    auto suffix = sequence.split(begin);
                    suffix.merge(std::move(sequence));
                    sequence = std::move(suffix);
                    std::rotate(expected.begin(), expected.begin() + begin, expected.end());
                    break;
                }
                case 4:
                    if (begin < expected.size()) {
                        sequence.erase(begin);
                        expected.erase(begin, 1);
                    }
                    sequence.insert(begin, "x");
                    expected.insert(begin, "x");
                    break;
                case 5:
                    assert(sequence.fold(begin, end) == expected.substr(begin, end - begin));
                    break;
                case 6: {
                    auto copy = sequence;
                    auto tail = copy.split(begin);
                    sequence.merge(std::move(tail));
                    expected += expected.substr(begin);
                    if (expected.size() > 40) {
                        sequence.split(18);
                        expected.resize(18);
                    }
                    break;
                }
            }
            assert(sequence.fold(0, sequence.size()) == expected);
        }
    }
}

void test_position_dependent_treap_at_scale() {
    constexpr std::size_t n = 200'000, operations = 200'000;
    cp::ImplicitTreap sequence(std::vector<Number>(n, 0), Number{0}, std::plus<>{}, sum_updates());
    Number first = 0, step = 0;
    for (std::size_t round = 0; round < operations / 5; ++round) {
        sequence.apply(0, n, {7, 2});
        sequence.reverse(0, n);
        sequence.apply(0, n, {3, -1});
        first += 7 + (step + 2) * (static_cast<Number>(n) - 1) + 3;
        step = -(step + 2) - 1;
        assert(sequence.fold(0, n / 2) == progression_sum(first, step, n / 2));
        assert(sequence.fold(n / 2, n) == progression_sum(first + step * static_cast<Number>(n / 2), step, n / 2));
    }
}

void test_position_dependent_link_cut() {
    std::mt19937 random(2089);
    for (std::size_t n = 1; n <= 24; ++n) {
        cp::LinkCutTree forest(std::vector<std::string>(n, "a"), std::string{}, std::plus<>{}, letter_updates());
        std::string expected(n, 'a');
        std::vector<std::vector<bool>> edges(n, std::vector<bool>(n));
        for (std::size_t v = 1; v < n; ++v) {
            edges[v][(v - 1) / 2] = edges[(v - 1) / 2][v] = true;
            assert(forest.link(v, (v - 1) / 2));
        }
        for (int operation = 0; operation < 540; ++operation) {
            const auto u = random() % n;
            const auto v = random() % n;
            std::vector<std::size_t> parents(n, n), queue{u}, path;
            parents[u] = u;
            for (std::size_t i = 0; i < queue.size(); ++i) {
                for (std::size_t j = 0; j < n; ++j) {
                    if (edges[queue[i]][j] && parents[j] == n) {
                        parents[j] = queue[i];
                        queue.push_back(j);
                    }
                }
            }
            if (parents[v] != n) {
                for (auto at = v; at != u; at = parents[at]) {
                    path.push_back(at);
                }
                path.push_back(u);
                std::reverse(path.begin(), path.end());
            }
            switch (random() % 6) {
                case 0:
                case 1: {
                    const auto root = forest.root(u);
                    const auto action = random_action(random);
                    assert(forest.apply_path(u, v, action) == !path.empty());
                    assert(forest.root(u) == root);
                    for (std::size_t i = 0; i < path.size(); ++i) {
                        expected[path[i]] = change_letter(expected[path[i]], action, static_cast<int>(i));
                    }
                    break;
                }
                case 2:
                    assert(forest.cut(u, v) == edges[u][v]);
                    edges[u][v] = edges[v][u] = false;
                    break;
                case 3:
                    assert(forest.link(u, v) == path.empty());
                    if (path.empty()) {
                        edges[u][v] = edges[v][u] = true;
                    }
                    break;
                case 4:
                    forest.reroot(v);
                    break;
                case 5: {
                    std::string fold;
                    for (const auto vertex : path) {
                        fold += expected[vertex];
                    }
                    if (path.empty()) {
                        assert(!forest.path_fold(u, v));
                    } else {
                        assert(forest.path_fold(u, v) == fold);
                        std::reverse(fold.begin(), fold.end());
                        assert(forest.path_fold(v, u) == fold);
                    }
                    break;
                }
            }
        }
        for (std::size_t v = 0; v < n; ++v) {
            assert(forest.path_fold(v, v) == expected.substr(v, 1));
        }
    }
}

void test_position_dependent_link_cut_at_scale() {
    constexpr std::size_t n = 200'000, operations = 200'000;
    constexpr Number span = static_cast<Number>(n) - 2;
    cp::LinkCutTree forest(std::vector<Number>(n, 0), Number{0}, std::plus<>{}, sum_updates());
    for (std::size_t v = 1; v < n; ++v) {
        assert(forest.link(v - 1, v));
    }
    std::size_t near = 1, far = n - 1;
    Number first = 0, step = 0, endpoint = 0;
    for (std::size_t round = 0; round < operations / 5; ++round) {
        assert(forest.apply_path(0, far, {1, 3}));
        assert(forest.apply_path(far, near, {2, -1}));
        endpoint += 1;
        // For a given chain vertex, distances from the two ends sum to span.
        const Number offset = near == 1 ? 0 : span;
        first += 1 + 3 * (1 + offset) + 2 - (span - offset);
        step += near == 1 ? 4 : -4;
        assert(forest.cut(0, near));
        assert(forest.link(0, far));
        std::swap(near, far);
        const Number center = static_cast<Number>(n / 2);
        const Number count = near == 1 ? center : static_cast<Number>(n) - center;
        const Number low = near == 1 ? 0 : center - 1;
        assert(forest.path_fold(0, n / 2) == endpoint + progression_sum(first + low * step, step, count));
    }
}

int main() {
    test_position_dependent_treap();
    test_position_dependent_treap_at_scale();
    test_position_dependent_link_cut();
    test_position_dependent_link_cut_at_scale();
}
