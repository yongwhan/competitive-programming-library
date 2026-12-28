// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LI_CHAO_TREE_HPP
#define CP_PRINT_LI_CHAO_TREE_HPP
#include <algorithm>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using std::move;
using std::sort;
using std::swap;
struct AffineLine {
    std::int64_t slope, intercept;
    std::int64_t at(std::int64_t x) const { return slope * x + intercept; }
};

class LiChaoTree {
    std::vector<std::int64_t> xs;
    std::vector<std::optional<AffineLine>> tree;

    void insert(int i, int l, int r, AffineLine line) {
        auto& current = tree[i];
        if (!current) { current = line; return; }
        int m = (l + r) / 2;
        bool left = line.at(xs[l]) < current->at(xs[l]);
        bool middle = line.at(xs[m]) < current->at(xs[m]);
        if (middle) swap(line, *current);
        if (r - l == 1) return;
        if (left != middle) insert(2*i, l, m, line);
        else insert(2*i+1, m, r, line);
    }

public:
    explicit LiChaoTree(std::vector<std::int64_t> coordinates)
        : xs(move(coordinates)) {
        sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        tree.resize(4 * xs.size());
    }

    void add_line(AffineLine line) {
        if (!xs.empty()) insert(1, 0, static_cast<int>(xs.size()), line);
    }

    std::optional<std::int64_t> minimum(std::int64_t x) const {
        int l = 0, r = static_cast<int>(xs.size()), i = 1;
        int pos = static_cast<int>(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin());
        if (pos == r || xs[pos] != x) return std::nullopt;
        std::optional<std::int64_t> result;
        while (true) {
            if (tree[i] && (!result || tree[i]->at(x) < *result)) result = tree[i]->at(x);
            if (r - l == 1) return result;
            int m = (l + r) / 2;
            if (pos < m) { i *= 2; r = m; }
            else { i = 2*i + 1; l = m; }
        }
    }
};
} // namespace cp
#endif
