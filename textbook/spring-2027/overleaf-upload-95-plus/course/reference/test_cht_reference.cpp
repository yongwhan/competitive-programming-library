#include "cht_reference.h"
#include <cassert>
#include <vector>

static long long brute(const std::vector<long long>& a,
                       const std::vector<long long>& b) {
    std::vector<long long> dp(a.size());
    for (std::size_t i = 1; i < a.size(); ++i) {
        dp[i] = (1LL << 62);
        for (std::size_t j = 0; j < i; ++j)
            dp[i] = std::min(dp[i], dp[j] + b[j] * a[i]);
    }
    return dp.back();
}

int main() {
    std::vector<long long> a{1, 2, 3, 10, 20, 30}, b{6, 5, 4, 3, 2, 0};
    assert(course_ref::logging_industry_min_cost(a, b) == brute(a, b));
    for (int n = 2; n <= 30; ++n) {
        a.resize(n); b.resize(n);
        for (int i = 0; i < n; ++i) { a[i] = i * i + 1; b[i] = n - i; }
        b.back() = 0;
        assert(course_ref::logging_industry_min_cost(a, b) == brute(a, b));
    }
}
