// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PALINDROMIC_TREE_HPP
#define CP_PRINT_PALINDROMIC_TREE_HPP
#include <array>
#include <string>
#include <vector>

namespace cp {
class PalindromicTree {
    struct Node {
        std::array<int, 26> next{};
        int length = 0, suffix = 0, parent = 0;
    };
    std::vector<Node> nodes = std::vector<Node>(2);
    std::string text;
    int last = 1;

    int extend(int node, int i) const {
        int left = i - nodes[node].length - 1;
        while (left < 0 || text[left] != text[i]) {
            node = nodes[node].suffix;
            left = i - nodes[node].length - 1;
        }
        return node;
    }

public:
    struct Links { int parent, suffix; };
    PalindromicTree() { nodes[0].length = -1; }

    int append(char letter) {
        int i = static_cast<int>(text.size()), c = letter - 'a';
        text.push_back(letter);
        int parent = extend(last, i);
        if (!nodes[parent].next[c]) {
            Node node;
            node.length = nodes[parent].length + 2;
            node.parent = parent;
            node.suffix = node.length == 1 ? 1
                : nodes[extend(nodes[parent].suffix, i)].next[c];
            nodes.push_back(node);
            nodes[parent].next[c] = static_cast<int>(nodes.size() - 1);
        }
        last = nodes[parent].next[c];
        return distinct_count();
    }

    int distinct_count() const { return static_cast<int>(nodes.size()) - 2; }
    int longest_suffix_id() const { return last - 1; }
    Links links(int id) const {
        const auto& node = nodes[id + 1];
        return {node.parent - 1, node.suffix - 1};
    }
};
} // namespace cp
#endif
