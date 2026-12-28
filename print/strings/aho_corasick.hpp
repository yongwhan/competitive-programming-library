// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_AHO_CORASICK_HPP
#define CP_PRINT_AHO_CORASICK_HPP
#include "../notation.hpp"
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
        State next[26]{};
        State parent = 0, failure = 0;
    };
    vector<Node> nodes{1};
    vector<State> order{0};

public:
    State add(string_view pattern) {
        State v = 0;
        for (char letter : pattern) {
            int c = letter - 'a';
            if (!nodes[v].next[c]) {
                nodes[v].next[c] = nodes.size();
                nodes.push_back(Node{{},v});
            }
            v = nodes[v].next[c];
        }
        return v;
    }

    // Insert all patterns before this single build.
    void build() {
        for (auto u : nodes[0].next) if (u) order.push_back(u);
        for (size_t i = 1; i < order.size(); ++i) {
            auto v = order[i];
            CP_FOR(c,26) {
                State fallback = nodes[nodes[v].failure].next[c];
                auto& to = nodes[v].next[c];
                if (to) {
                    nodes[to].failure = fallback;
                    order.push_back(to);
                } else to = fallback;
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
