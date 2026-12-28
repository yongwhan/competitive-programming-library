// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_AHO_CORASICK_HPP
#define CP_PRINT_AHO_CORASICK_HPP
#include <array>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::string_view;
using std::vector;

class AhoCorasick {
public:
    using State = int;

private:
    struct Node {
        std::array<State, 26> next{};
        State parent = 0, failure = 0;
    };
    vector<Node> nodes{Node{}};
    vector<State> order{0};

public:
    State add(string_view pattern) {
        State v = 0;
        for (char letter : pattern) {
            int c = letter - 'a';
            if (!nodes[v].next[c]) {
                nodes.push_back(Node{{}, v, 0});
                nodes[v].next[c] = static_cast<State>(nodes.size() - 1);
            }
            v = nodes[v].next[c];
        }
        return v;
    }

    // Insert all patterns before this single build.
    void build() {
        for (size_t i = 0; i < order.size(); ++i) {
            State v = order[i];
            for (int c = 0; c < 26; ++c) {
                State fallback = nodes[nodes[v].failure].next[c];
                auto& to = nodes[v].next[c];
                if (to) {
                    nodes[to].failure = v ? fallback : 0;
                    order.push_back(to);
                } else if (v) to = fallback;
            }
        }
    }

    size_t size() const { return nodes.size(); }
    State parent(State v) const { return nodes[v].parent; }
    State failure(State v) const { return nodes[v].failure; }
    State advance(State v, char letter) const { return nodes[v].next[letter-'a']; }

    Indices count_occurrences(string_view text) const {
        Indices result(nodes.size());
        State v = 0;
        for (char letter : text) ++result[v = advance(v, letter)];
        for (auto i = order.size(); i-- > 1;) result[failure(order[i])] += result[order[i]];
        return result;
    }
};
} // namespace cp
#endif
