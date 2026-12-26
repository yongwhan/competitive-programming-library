// SPDX-License-Identifier: MIT
#ifndef CP_AHO_CORASICK_HPP
#define CP_AHO_CORASICK_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {

// Dense automaton for lowercase English letters. State 0 is the empty prefix.
class AhoCorasick {
public:
    using State = int;

    State add(std::string_view pattern) {
        assert(!built_ && !pattern.empty());
        State state = 0;
        for (const char symbol : pattern) {
            const auto letter = index(symbol);
            auto next = nodes_[state].next[letter];
            if (next == 0) {
                if (nodes_.size() == static_cast<std::size_t>(std::numeric_limits<State>::max())) {
                    throw std::length_error("AhoCorasick state limit exceeded");
                }
                next = static_cast<State>(nodes_.size());
                nodes_.emplace_back();
                nodes_.back().parent = state;
                nodes_[state].next[letter] = next;
            }
            state = next;
        }
        return state;
    }

    void build() {
        if (built_) {
            return;
        }
        order_.reserve(nodes_.size());
        for (const auto child : nodes_[0].next) {
            if (child != 0) {
                order_.push_back(child);
            }
        }
        for (std::size_t i = 0; i < order_.size(); ++i) {
            const auto state = order_[i];
            auto& node = nodes_[state];
            for (std::size_t letter = 0; letter < node.next.size(); ++letter) {
                const auto fallback = nodes_[node.failure].next[letter];
                if (const auto child = node.next[letter]; child != 0) {
                    nodes_[child].failure = fallback;
                    order_.push_back(child);
                } else {
                    node.next[letter] = fallback;
                }
            }
        }
        built_ = true;
    }

    State advance(State state, char symbol) const {
        assert(built_ && state >= 0 && static_cast<std::size_t>(state) < nodes_.size());
        return nodes_[state].next[index(symbol)];
    }

    std::size_t size() const { return nodes_.size(); }

    State parent(State state) const { return nodes_[state].parent; }

    State failure(State state) const {
        assert(built_);
        return nodes_[state].failure;
    }

    // Counts overlapping occurrences of every trie prefix, indexed by state.
    std::vector<std::size_t> count_occurrences(std::string_view text) const {
        assert(built_);
        std::vector<std::size_t> counts(nodes_.size());
        counts[0] = 1;
        State state = 0;
        for (const char symbol : text) {
            state = advance(state, symbol);
            ++counts[state];
        }
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
            counts[nodes_[*it].failure] += counts[*it];
        }
        return counts;
    }

private:
    struct Node {
        std::array<State, 26> next{};
        State parent = 0;
        State failure = 0;
    };

    static std::size_t index(char symbol) {
        assert(symbol >= 'a' && symbol <= 'z');
        return static_cast<std::size_t>(symbol - 'a');
    }

    std::vector<Node> nodes_{1};
    std::vector<State> order_;
    bool built_ = false;
};

}  // namespace cp

#endif
