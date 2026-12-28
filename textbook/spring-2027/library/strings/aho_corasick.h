#pragma once
// Aho-Corasick automaton over lowercase letters 'a'..'z': multi-pattern
// matching with suffix links and exit (output) links.
// C++17, header-only, no I/O.
#include <array>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace cplib {

struct AhoCorasick {
    std::vector<std::array<int, 26>> next_;  // goto function after build()
    std::vector<int> link_;                  // suffix links
    std::vector<int> exit_;                  // nearest suffix-link ancestor with output
    std::vector<std::vector<int>> out_;      // pattern ids ending at this node
    std::vector<int> plen_;                  // pattern lengths by id
    bool built_ = false;

    AhoCorasick() { new_node(); }

    int new_node() {
        std::array<int, 26> e;
        e.fill(-1);
        next_.push_back(e);
        link_.push_back(0);
        exit_.push_back(0);
        out_.emplace_back();
        return (int)next_.size() - 1;
    }

    // Add a non-empty pattern of lowercase letters; returns its id.
    int add(const std::string& p) {
        int v = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (next_[v][c] < 0) next_[v][c] = new_node();
            v = next_[v][c];
        }
        int id = (int)plen_.size();
        out_[v].push_back(id);
        plen_.push_back((int)p.size());
        return id;
    }

    // Call once after all add()s, before find_all().
    void build() {
        std::queue<int> q;
        for (int c = 0; c < 26; c++) {
            int u = next_[0][c];
            if (u < 0) next_[0][c] = 0;
            else { link_[u] = 0; q.push(u); }
        }
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            exit_[v] = out_[link_[v]].empty() ? exit_[link_[v]] : link_[v];
            for (int c = 0; c < 26; c++) {
                int u = next_[v][c];
                if (u < 0) next_[v][c] = next_[link_[v]][c];
                else { link_[u] = next_[link_[v]][c]; q.push(u); }
            }
        }
        built_ = true;
    }

    // All matches as (start position in text, pattern id), in text order.
    std::vector<std::pair<int, int>> find_all(const std::string& text) const {
        std::vector<std::pair<int, int>> res;
        int v = 0;
        for (int i = 0; i < (int)text.size(); i++) {
            v = next_[v][text[i] - 'a'];
            for (int u = out_[v].empty() ? exit_[v] : v; u != 0; u = exit_[u])
                for (int id : out_[u]) res.push_back({i - plen_[id] + 1, id});
        }
        return res;
    }
};

}  // namespace cplib
