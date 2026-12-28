#pragma once
#include <vector>

namespace cplib {
struct CommonIndependentSet {
    std::vector<char> chosen, rankSide; // r1(rankSide) + r2(complement)
};

// Oracles accept a const vector<char>& and test independence.
template <class First, class Second>
CommonIndependentSet matroid_intersection(int m, First first, Second second) {
    std::vector<char> chosen(m), sink(m);
    auto trial = [&](auto& independent, int add, int remove) {
        chosen[add] = 1;
        if (remove >= 0) chosen[remove] = 0;
        bool ok = independent(static_cast<const std::vector<char>&>(chosen));
        if (remove >= 0) chosen[remove] = 1;
        chosen[add] = 0;
        return ok;
    };
    for (;;) {
        std::vector<int> parent(m, -2), queue;
        for (int y = 0; y < m; ++y) {
            if (chosen[y]) continue;
            sink[y] = trial(second, y, -1);
            if (trial(first, y, -1)) {
                parent[y] = -1;
                queue.push_back(y);
            }
        }
        int end = -1;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            int u = queue[i];
            if (!chosen[u] && sink[u]) {
                end = u;
                break;
            }
            for (int v = 0; v < m; ++v) {
                if (parent[v] != -2 || chosen[u] == chosen[v]) continue;
                bool arc = chosen[u] ? trial(first, v, u) : trial(second, u, v);
                if (arc) {
                    parent[v] = u;
                    queue.push_back(v);
                }
            }
        }
        if (end < 0) {
            std::vector<char> side(m);
            for (int i = 0; i < m; ++i) side[i] = parent[i] == -2;
            return {chosen, side};
        }
        for (int u = end; u != -1; u = parent[u]) chosen[u] ^= 1;
    }
}
}  // namespace cplib
