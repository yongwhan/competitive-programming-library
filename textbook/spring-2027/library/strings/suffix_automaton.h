#pragma once
// Suffix automaton: distinct substring count and per-substring occurrence
// counts. O(n log sigma) construction using std::map transitions.
// C++17, header-only, no I/O.
#include <algorithm>
#include <map>
#include <string>
#include <vector>

namespace cplib {

struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1;
        std::map<char, int> next;
        long long cnt = 0;  // occurrences of substrings in this state (after build_counts)
    };

    std::vector<State> st;
    int last = 0;

    SuffixAutomaton() { st.emplace_back(); }

    explicit SuffixAutomaton(const std::string& s) : SuffixAutomaton() {
        for (char c : s) extend(c);
        build_counts();
    }

    void extend(char c) {
        int cur = (int)st.size();
        st.emplace_back();
        st[cur].len = st[last].len + 1;
        st[cur].cnt = 1;
        int p = last;
        while (p != -1 && !st[p].next.count(c)) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                State qc = st[q];  // copy first: push_back may reallocate
                st.push_back(qc);
                st[clone].len = st[p].len + 1;
                st[clone].cnt = 0;
                while (p != -1 && st[p].next.count(c) && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = clone;
                st[cur].link = clone;
            }
        }
        last = cur;
    }

    // Propagate occurrence counts along suffix links. Call once, after all
    // extend()s (the string constructor does this automatically).
    void build_counts() {
        std::vector<int> offset(st[last].len + 1);
        for (const auto& state : st) ++offset[state.len];
        for (std::size_t len = 1; len < offset.size(); ++len)
            offset[len] += offset[len - 1];

        std::vector<int> order(st.size());
        for (int v = 0; v < static_cast<int>(st.size()); ++v)
            order[--offset[st[v].len]] = v;
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int v = *it;
            if (st[v].link >= 0) st[st[v].link].cnt += st[v].cnt;
        }
    }

    // Number of distinct non-empty substrings.
    long long distinct_substrings() const {
        long long total = 0;
        for (size_t v = 1; v < st.size(); v++)
            total += st[v].len - st[st[v].link].len;
        return total;
    }

    // Number of overlapping occurrences of a nonempty p; 0 if absent.
    long long count_occurrences(const std::string& p) const {
        int v = 0;
        for (char c : p) {
            auto it = st[v].next.find(c);
            if (it == st[v].next.end()) return 0;
            v = it->second;
        }
        return st[v].cnt;
    }
};

}  // namespace cplib
