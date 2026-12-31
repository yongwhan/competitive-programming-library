#pragma once

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace course_ref {

struct LiChaoLine {
    long long m = 0, b = 0;
    int id = -1;
    __int128 eval(long long x) const { return (__int128)m * x + b; }
    std::pair<__int128, int> key(long long x) const { return {eval(x), id}; }
};

class DiscreteLiChaoMin {
    std::vector<long long> xs;
    std::vector<LiChaoLine> tree;
    std::vector<unsigned char> used;

    void add(LiChaoLine line, int node, int left, int right) {
        if (!used[node]) { tree[node] = line; used[node] = 1; return; }
        int mid = (left + right) / 2;
        bool better_left = line.key(xs[left]) < tree[node].key(xs[left]);
        bool better_mid = line.key(xs[mid]) < tree[node].key(xs[mid]);
        if (better_mid) std::swap(line, tree[node]);
        if (left == right) return;
        if (better_left != better_mid) add(line, node * 2, left, mid);
        else add(line, node * 2 + 1, mid + 1, right);
    }

    std::pair<__int128, int> query(int index, int node, int left, int right) const {
        const auto answer = tree[node].key(xs[index]);
        if (left == right) return answer;
        int mid = (left + right) / 2;
        if (index <= mid && used[node * 2])
            return std::min(answer, query(index, node * 2, left, mid));
        if (index > mid && used[node * 2 + 1])
            return std::min(answer, query(index, node * 2 + 1, mid + 1, right));
        return answer;
    }

public:
    explicit DiscreteLiChaoMin(std::vector<long long> coordinates)
        : xs(std::move(coordinates)), tree(xs.size() * 4 + 4),
          used(xs.size() * 4 + 4, 0) {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        assert(!xs.empty());
    }
    void add(long long m, long long b, int id = -1) {
        add({m, b, id}, 1, 0, int(xs.size()) - 1);
    }
    // x must be a registered coordinate. Empty hulls return nullopt.
    std::optional<std::pair<__int128, int>> query_wide(long long x) const {
        int index = int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin());
        assert(index < int(xs.size()) && xs[index] == x);
        if (!used[1]) return std::nullopt;
        return query(index, 1, 0, int(xs.size()) - 1);
    }
    // The narrow interface requires a nonempty hull and a representable minimum.
    std::pair<long long, int> query_choice(long long x) const {
        const auto answer = query_wide(x);
        assert(answer);
        const auto [value, id] = *answer;
        assert(value >= std::numeric_limits<long long>::min());
        assert(value <= std::numeric_limits<long long>::max());
        return {static_cast<long long>(value), id};
    }
    long long query_x(long long x) const { return query_choice(x).first; }
};

inline long long logging_industry_min_cost(const std::vector<long long>& a,
                                           const std::vector<long long>& b) {
    assert(!a.empty() && a.size() == b.size());
    DiscreteLiChaoMin hull(a);
    std::vector<long long> dp(a.size());
    hull.add(b[0], 0);
    for (std::size_t i = 1; i < a.size(); ++i) {
        dp[i] = hull.query_x(a[i]);
        hull.add(b[i], dp[i]);
    }
    return dp.back();
}

}  // namespace course_ref
