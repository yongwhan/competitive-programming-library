// SPDX-License-Identifier: MIT
#ifndef CP_SUFFIX_AUTOMATON_HPP
#define CP_SUFFIX_AUTOMATON_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {

// Index one fixed text over the lowercase English alphabet.
class SuffixAutomaton {
public:
    explicit SuffixAutomaton(std::string_view text) : text_length_(text.size()) {
        if (text_length_ > static_cast<std::size_t>(std::numeric_limits<int>::max()) / 2) {
            throw std::length_error("suffix automaton state limit exceeded");
        }
        nodes_.reserve(text.empty() ? 1 : 2 * text.size());
        for (const char ch : text) {
            extend(letter(ch));
        }
        accumulate_occurrences();
    }

    std::size_t count_occurrences(std::string_view pattern) const {
        if (pattern.empty()) {
            return text_length_ + 1;
        }
        int state = 0;
        for (const char ch : pattern) {
            state = nodes_[state].next[letter(ch)];
            if (state == 0) {
                return 0;
            }
        }
        return nodes_[state].occurrences;
    }

    std::uint64_t distinct_substrings() const { return distinct_; }

private:
    struct Node {
        std::array<int, 26> next{};
        int link = -1;
        std::size_t length = 0;
        std::size_t occurrences = 0;
    };

    static std::size_t letter(char ch) {
        assert(ch >= 'a' && ch <= 'z');
        return static_cast<std::size_t>(ch - 'a');
    }

    void extend(std::size_t symbol) {
        const auto current = static_cast<int>(nodes_.size());
        nodes_.emplace_back();
        nodes_[current].length = nodes_[last_].length + 1;
        nodes_[current].occurrences = 1;
        int p = last_;
        while (p >= 0 && nodes_[p].next[symbol] == 0) {
            nodes_[p].next[symbol] = current;
            p = nodes_[p].link;
        }
        if (p < 0) {
            nodes_[current].link = 0;
        } else {
            const int q = nodes_[p].next[symbol];
            if (nodes_[q].length == nodes_[p].length + 1) {
                nodes_[current].link = q;
            } else {
                const auto clone = static_cast<int>(nodes_.size());
                nodes_.push_back(nodes_[q]);
                nodes_[clone].length = nodes_[p].length + 1;
                nodes_[clone].occurrences = 0;
                while (p >= 0 && nodes_[p].next[symbol] == q) {
                    nodes_[p].next[symbol] = clone;
                    p = nodes_[p].link;
                }
                nodes_[q].link = nodes_[current].link = clone;
            }
        }
        last_ = current;
    }

    void accumulate_occurrences() {
        std::vector<std::size_t> ends(text_length_ + 1);
        for (const auto& node : nodes_) {
            ++ends[node.length];
        }
        for (std::size_t i = 1; i < ends.size(); ++i) {
            ends[i] += ends[i - 1];
        }
        std::vector<std::size_t> order(nodes_.size());
        for (std::size_t i = 0; i < nodes_.size(); ++i) {
            order[--ends[nodes_[i].length]] = i;
        }
        for (std::size_t i = order.size() - 1; i > 0; --i) {
            const auto& node = nodes_[order[i]];
            auto& suffix = nodes_[node.link];
            suffix.occurrences += node.occurrences;
            distinct_ += node.length - suffix.length;
        }
    }

    std::size_t text_length_;
    std::vector<Node> nodes_{1};
    int last_ = 0;
    std::uint64_t distinct_ = 0;
};

}  // namespace cp
#endif
