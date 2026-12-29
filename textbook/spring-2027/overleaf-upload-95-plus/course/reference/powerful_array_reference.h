#pragma once
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

// Ranges are half-open. Values are in [1, 1000000].
inline std::vector<long long> powerful_array(
    const std::vector<int>& a, const std::vector<std::pair<int,int>>& ranges) {
    struct Query { int l, r, id, block; };
    std::vector<long long> answer(ranges.size());
    if (ranges.empty()) return answer;
    int n = int(a.size()), q = int(ranges.size());
    int width = std::max(1, int(n / std::sqrt(double(q))));
    std::vector<Query> order;
    order.reserve(q);
    for (int i = 0; i < q; ++i) {
        auto [l,r] = ranges[i];
        order.push_back({l,r,i,l/width});
    }
    std::sort(order.begin(), order.end(), [](const Query& x, const Query& y) {
        if (x.block != y.block) return x.block < y.block;
        return x.block % 2 ? x.r > y.r : x.r < y.r;
    });
    std::vector<int> count(1 + *std::max_element(a.begin(), a.end()));
    long long power = 0;
    auto add = [&](int i) {
        int v = a[i];
        power += (2LL * count[v] + 1) * v;
        ++count[v];
    };
    auto remove = [&](int i) {
        int v = a[i];
        --count[v];
        power -= (2LL * count[v] + 1) * v;
    };

    int left = 0, right = 0;
    for (const Query& query : order) {
        while (left > query.l) add(--left);
        while (right < query.r) add(right++);
        while (left < query.l) remove(left++);
        while (right > query.r) remove(--right);
        answer[query.id] = power;
    }
    return answer;
}
