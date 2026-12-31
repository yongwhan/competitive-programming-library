#include "cht_reference.h"
#include <cassert>
#include <climits>
#include <random>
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

static void check_wide_queries() {
    const std::vector<long long> coordinates{LLONG_MIN, LLONG_MAX - 1, LLONG_MAX};
    course_ref::DiscreteLiChaoMin hull(coordinates);
    assert(!hull.query_wide(LLONG_MAX));
    hull.add(LLONG_MAX, LLONG_MAX, 7);
    auto answer = hull.query_wide(LLONG_MAX);
    const __int128 positive = __int128(LLONG_MAX) * LLONG_MAX + LLONG_MAX;
    assert(positive > (__int128(1) << 120));
    assert(answer && answer->first == positive && answer->second == 7);
    hull.add(LLONG_MAX, LLONG_MAX, 2);
    assert(hull.query_wide(LLONG_MAX)->second == 2);
    hull.add(LLONG_MIN, LLONG_MIN, 3);
    assert(hull.query_wide(LLONG_MAX)->first ==
           __int128(LLONG_MIN) * LLONG_MAX + LLONG_MIN);

    std::mt19937 rng(30321);
    const std::vector<long long> keys{LLONG_MIN, -1, 0, 1, LLONG_MAX};
    for (int trial = 0; trial < 2000; ++trial) {
        course_ref::DiscreteLiChaoMin tree(keys);
        std::vector<course_ref::LiChaoLine> lines;
        for (int step = 0; step < 12; ++step) {
            lines.push_back({keys[rng() % keys.size()], keys[rng() % keys.size()],
                             11 - step});
            const auto& line = lines.back();
            tree.add(line.m, line.b, line.id);
            for (long long x : keys) {
                auto expected = lines.front().key(x);
                for (const auto& candidate : lines)
                    expected = std::min(expected, candidate.key(x));
                assert(tree.query_wide(x) == expected);
            }
        }
    }
}

int main() {
    check_wide_queries();
    std::vector<long long> a{1, 2, 3, 10, 20, 30}, b{6, 5, 4, 3, 2, 0};
    assert(course_ref::logging_industry_min_cost(a, b) == brute(a, b));
    for (int n = 2; n <= 30; ++n) {
        a.resize(n); b.resize(n);
        for (int i = 0; i < n; ++i) { a[i] = i * i + 1; b[i] = n - i; }
        b.back() = 0;
        assert(course_ref::logging_industry_min_cost(a, b) == brute(a, b));
    }
}
