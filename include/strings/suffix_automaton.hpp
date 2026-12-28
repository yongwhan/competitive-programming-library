// SPDX-License-Identifier: MIT
#ifndef CP_SUFFIX_AUTOMATON_HPP
#define CP_SUFFIX_AUTOMATON_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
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
        const auto state = find_state(pattern);
        return state == 0 ? 0 : nodes_[state].occurrences;
    }

    std::optional<std::size_t> first_occurrence(std::string_view pattern) const {
        if (pattern.empty()) {
            return 0;
        }
        const auto state = find_state(pattern);
        if (state == 0) {
            return std::nullopt;
        }
        return nodes_[state].first_end + 1 - pattern.size();
    }

    std::uint64_t distinct_substrings() const { return distinct_; }

    // One-based rank across all nonempty substrings, including every occurrence.
    std::optional<std::string> kth_substring_with_multiplicity(std::uint64_t rank) const {
        if (rank == 0) {
            return std::nullopt;
        }
        const auto order = length_order();
        std::vector<std::uint64_t> weight(nodes_.size());
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            const auto state = *it;
            auto total = state == 0 ? std::uint64_t{0} : nodes_[state].occurrences;
            for (const auto next : nodes_[state].next) {
                if (next != 0) {
                    total += weight[next];
                }
            }
            weight[state] = total;
        }
        if (rank > weight[0]) {
            return std::nullopt;
        }
        std::string result;
        int state = 0;
        while (true) {
            for (std::size_t c = 0; c < nodes_[state].next.size(); ++c) {
                const auto next = nodes_[state].next[c];
                if (next == 0) {
                    continue;
                }
                if (rank <= weight[next]) {
                    result.push_back(static_cast<char>('a' + c));
                    if (rank <= nodes_[next].occurrences) {
                        return result;
                    }
                    rank -= nodes_[next].occurrences;
                    state = next;
                    break;
                }
                rank -= weight[next];
            }
        }
    }

private:
    struct Node {
        std::array<int, 26> next{};
        int link = -1;
        std::uint32_t first_end = 0;
        std::size_t length = 0;
        std::size_t occurrences = 0;
    };

    static std::size_t letter(char ch) {
        assert(ch >= 'a' && ch <= 'z');
        return static_cast<std::size_t>(ch - 'a');
    }

    int find_state(std::string_view pattern) const {
        int state = 0;
        for (const char ch : pattern) {
            state = nodes_[state].next[letter(ch)];
            if (state == 0) {
                break;
            }
        }
        return state;
    }

    void extend(std::size_t symbol) {
        const auto current = static_cast<int>(nodes_.size());
        nodes_.emplace_back();
        nodes_[current].length = nodes_[last_].length + 1;
        nodes_[current].occurrences = 1;
        nodes_[current].first_end = static_cast<std::uint32_t>(nodes_[current].length - 1);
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

    std::vector<std::size_t> length_order() const {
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
        return order;
    }

    void accumulate_occurrences() {
        const auto order = length_order();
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
