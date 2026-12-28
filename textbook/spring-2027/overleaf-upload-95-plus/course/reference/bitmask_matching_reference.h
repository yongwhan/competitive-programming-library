#pragma once
#include <cassert>
#include <vector>
namespace course_ref {
inline int perfect_matching_count(const std::vector<std::vector<int>>& allowed,
                                  int mod = 1000000007) {
    int n = int(allowed.size()); assert(n <= 24);
    for (const auto& row : allowed) assert(int(row.size()) == n);
    std::vector<int> dp(1u << n); dp[0] = 1;
    for (unsigned mask = 0; mask < dp.size(); ++mask) {
        int person = __builtin_popcount(mask);
        if (person == n) continue;
        for (int job = 0; job < n; ++job) if (!(mask >> job & 1u) && allowed[person][job]) {
            int& target = dp[mask | (1u << job)];
            target += dp[mask]; if (target >= mod) target -= mod;
        }
    }
    return dp.back();
}
}  // namespace course_ref
