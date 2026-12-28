// SPDX-License-Identifier: MIT
#ifndef CP_PALINDROMIC_TREE_HPP
#define CP_PALINDROMIC_TREE_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace cp {

// An append-only index of distinct lowercase palindromes.
class PalindromicTree {
public:
    struct Palindrome {
        std::size_t first_begin;
        std::size_t length;
        std::size_t occurrences;
    };

    struct Links {
        std::int64_t parent;
        std::size_t suffix;
    };

    PalindromicTree() : nodes_(2) {
        nodes_[0].length = -1;
    }

    // Return the distinct nonempty palindrome count in the new prefix.
    std::size_t append(char letter) {
        if (letter < 'a' || letter > 'z') {
            throw std::invalid_argument("palindromic tree expects lowercase English letters");
        }
        if (text_.size() >= std::numeric_limits<NodeIndex>::max() - 1 ||
            text_.size() >= static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max())) {
            throw std::length_error("palindromic tree index limit reached");
        }
        const auto symbol = static_cast<std::size_t>(letter - 'a');
        const auto position = static_cast<std::ptrdiff_t>(text_.size());
        text_.push_back(letter);
        const auto inner = extendable(last_, position, letter);
        if (nodes_[inner].next[symbol] == 0) {
            Node node;
            node.length = nodes_[inner].length + 2;
            node.first_begin = static_cast<std::size_t>(position + 1 - node.length);
            node.parent = inner;
            node.suffix = 1;
            if (node.length > 1) {
                const auto suffix_inner = extendable(nodes_[inner].suffix, position, letter);
                node.suffix = nodes_[suffix_inner].next[symbol];
            }
            try {
                nodes_.push_back(node);
            } catch (...) {
                text_.pop_back();
                throw;
            }
            nodes_[inner].next[symbol] = static_cast<NodeIndex>(nodes_.size() - 1);
        }
        last_ = nodes_[inner].next[symbol];
        ++nodes_[last_].longest_suffix_count;
        return distinct_count();
    }

    std::size_t distinct_count() const {
        return nodes_.size() - 2;
    }

    // Nonempty IDs start at one in discovery order. Zero denotes the empty suffix.
    std::size_t longest_suffix_id() const {
        return last_ - 1;
    }

    std::size_t longest_suffix_length() const {
        return static_cast<std::size_t>(nodes_[last_].length);
    }

    // The parent removes the two outer letters. The length -1 root has ID -1.
    Links links(std::size_t id) const {
        assert(id > 0 && id <= distinct_count());
        const auto& node = nodes_[id + 1];
        return {static_cast<std::int64_t>(node.parent) - 1, node.suffix - 1};
    }

    // Counts include overlaps. The returned snapshot is in first-discovery order.
    std::vector<Palindrome> palindromes() const {
        std::vector<std::size_t> counts(nodes_.size());
        for (std::size_t i = 2; i < nodes_.size(); ++i) {
            counts[i] = nodes_[i].longest_suffix_count;
        }
        std::vector<Palindrome> result(distinct_count());
        for (auto i = nodes_.size(); i-- > 2;) {
            const auto& node = nodes_[i];
            result[i - 2] = {node.first_begin, static_cast<std::size_t>(node.length), counts[i]};
            counts[node.suffix] += counts[i];
        }
        return result;
    }

private:
    using NodeIndex = std::uint32_t;

    struct Node {
        std::ptrdiff_t length = 0;
        std::size_t first_begin = 0;
        std::size_t longest_suffix_count = 0;
        NodeIndex parent = 0;
        NodeIndex suffix = 0;
        std::array<NodeIndex, 26> next{};
    };

    NodeIndex extendable(NodeIndex node, std::ptrdiff_t position, char letter) const {
        while (true) {
            const auto left = position - 1 - nodes_[node].length;
            if (left >= 0 && text_[static_cast<std::size_t>(left)] == letter) {
                return node;
            }
            node = nodes_[node].suffix;
        }
    }

    std::vector<Node> nodes_;
    std::string text_;
    NodeIndex last_ = 1;
};

}  // namespace cp
#endif
