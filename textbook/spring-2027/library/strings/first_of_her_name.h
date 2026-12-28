#pragma once
#include <array>
#include <string>
#include <vector>

namespace cplib {

// Uppercase, nonempty patterns. Insert all patterns before build().
class SuffixCounts {
    struct Node {
        std::array<int, 26> go{};
        int fail = 0;
    };

    std::vector<Node> nodes;
    std::vector<int> bfs;

public:
    explicit SuffixCounts(int maxNodes) {
        nodes.reserve(maxNodes);
        nodes.emplace_back();
    }

    int insert(const std::string& pattern) {
        int v = 0;
        for (char ch : pattern) {
            int c = ch - 'A';
            if (nodes[v].go[c] == 0) {
                nodes[v].go[c] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            v = nodes[v].go[c];
        }
        return v;
    }

    void build() {
        bfs.reserve(nodes.size());
        bfs.push_back(0);
        for (int child : nodes[0].go)
            if (child != 0) bfs.push_back(child);

        for (std::size_t i = 1; i < bfs.size(); ++i) {
            int v = bfs[i], f = nodes[v].fail;
            for (int c = 0; c < 26; ++c) {
                int child = nodes[v].go[c];
                if (child == 0) {
                    nodes[v].go[c] = nodes[f].go[c];
                } else {
                    nodes[child].fail = nodes[f].go[c];
                    bfs.push_back(child);
                }
            }
        }
    }

    int advance(int v, char ch) const { return nodes[v].go[ch - 'A']; }

    int size() const { return static_cast<int>(nodes.size()); }

    // One seed per endpoint, then subtree sums in the failure tree.
    void aggregate(std::vector<int>& hits) const {
        for (std::size_t i = bfs.size(); i > 1; --i) {
            int v = bfs[i - 1];
            hits[nodes[v].fail] += hits[v];
        }
    }
};

// People 1..n, with p[i] < i and letter[0] unused.
inline void name_prefix_counts(
    const SuffixCounts& ac, const std::vector<int>& p,
    const std::string& letter, std::vector<int>& terminals
) {
    std::vector<int> state(p.size()), hits(ac.size());
    for (std::size_t i = 1; i < p.size(); ++i) {
        state[i] = ac.advance(state[p[i]], letter[i]);
        ++hits[state[i]];
    }
    ac.aggregate(hits);
    for (int& terminal : terminals) terminal = hits[terminal];
}

}  // namespace cplib
