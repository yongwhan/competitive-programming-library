#pragma once
#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace cplib {

// Append lowercase letters. Nodes 0 and 1 have lengths -1 and 0.
class Eertree {
public:
    struct Node {
        int length;
        int link;
        int firstEnd;
        int hits = 0;
        std::array<int, 26> next{};
    };

    explicit Eertree(std::size_t capacity = 0) {
        text.reserve(capacity);
        nodes.reserve(capacity + 2);
        nodes.push_back({-1, 0, -1});
        nodes.push_back({0, 0, -1});
    }

    // Return the ID of the longest palindromic suffix after this append.
    int append(char letter) {
        int end = static_cast<int>(text.size());
        text.push_back(letter);
        int c = letter - 'a';
        int inner = extendable(last, end);

        if (nodes[inner].next[c] == 0) {
            int length = nodes[inner].length + 2;
            int link = 1;
            if (length > 1) {
                int shorter = extendable(nodes[inner].link, end);
                link = nodes[shorter].next[c];
            }
            nodes[inner].next[c] = static_cast<int>(nodes.size());
            nodes.push_back({length, link, end});
        }

        last = nodes[inner].next[c];
        ++nodes[last].hits;
        return last;
    }

    const std::vector<Node>& states() const { return nodes; }

    // The stored hits are seeds, so repeated calls do not double count.
    std::vector<int> occurrence_counts() const {
        std::vector<int> count;
        count.reserve(nodes.size());
        for (const auto& node : nodes) count.push_back(node.hits);
        for (int v = static_cast<int>(nodes.size()) - 1; v >= 2; --v)
            count[nodes[v].link] += count[v];
        return count;
    }

private:
    std::string text;
    std::vector<Node> nodes;
    int last = 1;

    int extendable(int v, int end) const {
        for (;;) {
            int left = end - nodes[v].length - 1;
            if (left >= 0 && text[left] == text[end]) return v;
            v = nodes[v].link;
        }
    }
};

inline long long max_palindrome_occurrence_value(const std::string& text) {
    Eertree tree(text.size());
    for (char c : text) tree.append(c);
    auto count = tree.occurrence_counts();
    long long answer = 0;
    for (std::size_t v = 2; v < count.size(); ++v)
        answer = std::max(answer, 1LL * count[v] * tree.states()[v].length);
    return answer;
}

}  // namespace cplib
