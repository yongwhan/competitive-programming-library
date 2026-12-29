// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "strings/distinct_subsequences.hpp"
#include "strings/inverse_burrows_wheeler.hpp"
#include "strings/suffix_array.hpp"
#include "strings/suffix_automaton.hpp"

void test_distinct_subsequences() {
    std::mt19937 rng(19344);
    for (int trial = 0; trial < 140; ++trial) {
        std::string text(1 + rng() % 10, 'a');
        for (auto& ch : text) ch += static_cast<char>(rng() % 4);
        std::set<std::string> expected;
        for (std::size_t mask = 1; mask < (std::size_t{1} << text.size()); ++mask) {
            std::string piece;
            for (std::size_t i = 0; i < text.size(); ++i) {
                if ((mask >> i) & 1) piece.push_back(text[i]);
            }
            expected.insert(piece);
        }
        std::vector<std::size_t> symbols;
        for (char ch : text) symbols.push_back(static_cast<std::size_t>(ch - 'a') * 257);
        for (const auto mod : {1u, 7u, 1'000'000'007u}) {
            assert(cp::count_distinct_nonempty_subsequences(text, mod) == expected.size() % mod);
            assert(cp::count_distinct_nonempty_subsequences(symbols, 772, mod) == expected.size() % mod);
        }
    }
    assert(cp::count_distinct_nonempty_subsequences("", 7) == 0);
    assert(cp::count_distinct_nonempty_subsequences({}, 0, 7) == 0);
    assert(cp::count_distinct_nonempty_subsequences("\x80\xff\x80", 7) == 6);
}

void test_inverse_burrows_wheeler() {
    assert(!cp::inverse_burrows_wheeler("", '#'));
    assert(!cp::inverse_burrows_wheeler("abc", '#'));
    assert(!cp::inverse_burrows_wheeler("aa##", '#'));
    assert(!cp::inverse_burrows_wheeler("#aaaa", '#'));
    assert(cp::inverse_burrows_wheeler("#", '#') == std::string{});

    std::mt19937 rng(19348);
    for (int trial = 0; trial < 220; ++trial) {
        std::string text(rng() % 28, 'a');
        for (auto& ch : text) ch += static_cast<char>(rng() % 4);
        const auto marked = text + '#';
        std::vector<std::string> rotations;
        for (std::size_t i = 0; i < marked.size(); ++i) {
            rotations.push_back(marked.substr(i) + marked.substr(0, i));
        }
        std::sort(rotations.begin(), rotations.end());
        std::string last;
        for (const auto& rotation : rotations) last.push_back(rotation.back());
        assert(cp::inverse_burrows_wheeler(last, '#') == text);
    }
}

void test_lowercase_string_from_suffix_array() {
    assert(cp::lowercase_string_from_suffix_array({}) == std::string{});
    assert(!cp::lowercase_string_from_suffix_array({0, 0}));
    assert(!cp::lowercase_string_from_suffix_array({0, 2}));
    std::vector<std::size_t> impossible;
    for (std::size_t i = 0; i < 52; i += 2) impossible.push_back(i);
    for (std::size_t i = 52; i > 0; i -= 2) impossible.push_back(i - 1);
    assert(!cp::lowercase_string_from_suffix_array(impossible));

    std::vector<std::size_t> order{0, 1, 2, 3, 4, 5};
    do {
        const auto text = cp::lowercase_string_from_suffix_array(order);
        assert(text && cp::suffix_array(*text) == order);
    } while (std::next_permutation(order.begin(), order.end()));
}

void test_suffix_automaton_order_and_positions() {
    const cp::SuffixAutomaton empty("");
    assert(empty.first_occurrence("") == 0);
    assert(!empty.first_occurrence("a") && !empty.kth_substring_with_multiplicity(1));

    std::mt19937 rng(19345);
    for (int trial = 0; trial < 160; ++trial) {
        std::string text(1 + rng() % 9, 'a');
        for (auto& ch : text) ch += static_cast<char>(rng() % 4);
        std::vector<std::string> substrings;
        for (std::size_t i = 0; i < text.size(); ++i) {
            for (std::size_t j = i + 1; j <= text.size(); ++j) {
                substrings.push_back(text.substr(i, j - i));
            }
        }
        std::sort(substrings.begin(), substrings.end());
        const cp::SuffixAutomaton index(text);
        assert(!index.first_occurrence("z"));
        assert(!index.kth_substring_with_multiplicity(0));
        assert(!index.kth_substring_with_multiplicity(substrings.size() + 1));
        for (std::size_t k = 0; k < substrings.size(); ++k) {
            assert(index.first_occurrence(substrings[k]) == text.find(substrings[k]));
            assert(index.kth_substring_with_multiplicity(k + 1) == substrings[k]);
        }
    }
}

int main() {
    test_distinct_subsequences();
    test_inverse_burrows_wheeler();
    test_lowercase_string_from_suffix_array();
    test_suffix_automaton_order_and_positions();
}
