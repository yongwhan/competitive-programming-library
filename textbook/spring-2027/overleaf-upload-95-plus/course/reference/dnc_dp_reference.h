#pragma once

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace course_ref {

namespace detail {

// cost(l, r) is the cost of the nonempty half-open interval [l, r).
// All reachable sums must fit long long. The legal cost rectangles are Monge.
template<class Cost>
std::vector<long long> monge_prefix_costs(int length, int groups, const Cost& cost) {
    std::vector<long long> previous(length + 1), current(length + 1);
    for (int i = 1; i <= length; ++i) previous[i] = cost(0, i);
    for (int layer = 2; layer <= groups; ++layer) {
        auto solve = [&](auto&& self, int left, int right, int first, int last) -> void {
            if (left > right) return;
            int mid = left + (right - left) / 2;
            assert(first <= std::min(last, mid - 1));
            int best = first;
            long long value = previous[first] + cost(first, mid);
            for (int j = first + 1; j <= std::min(last, mid - 1); ++j) {
                long long candidate = previous[j] + cost(j, mid);
                if (candidate < value) {
                    value = candidate;
                    best = j;
                }
            }
            current[mid] = value;
            self(self, left, mid - 1, first, best);
            self(self, mid + 1, right, best, last);
        };
        solve(solve, layer, length, layer - 1, length - 1);
        previous.swap(current);
    }
    return previous;
}

class GondolaCosts {
    std::vector<std::vector<long long>> prefix;
public:
    explicit GondolaCosts(const std::vector<std::vector<int>>& u)
        : prefix(u.size() + 1, std::vector<long long>(u.size() + 1)) {
        for (std::size_t i = 1; i <= u.size(); ++i)
            for (std::size_t j = 1; j <= u.size(); ++j)
                prefix[i][j] = u[i - 1][j - 1] + prefix[i - 1][j] +
                               prefix[i][j - 1] - prefix[i - 1][j - 1];
    }

    long long operator()(int l, int r) const {
        return (prefix[r][r] - prefix[l][r] - prefix[r][l] + prefix[l][l]) / 2;
    }
};

}  // namespace detail

template<class Cost>
std::vector<int> reconstruct_monge_partition(int n, int groups, const Cost& cost) {
    assert(groups >= 1 && groups <= n);
    std::vector<int> ends;
    ends.reserve(groups);
    auto split = [&](auto&& self, int left, int right, int k) -> void {
        if (k == 1) {
            ends.push_back(right);
            return;
        }
        int half = k / 2;
        int length = right - left;
        int cut = half;
        {
            auto f = detail::monge_prefix_costs(length, half,
                [&](int l, int r) { return cost(left + l, left + r); });
            auto b = detail::monge_prefix_costs(length, k - half,
                [&](int l, int r) { return cost(right - r, right - l); });
            long long best = f[cut] + b[length - cut];
            for (int i = half + 1; i <= length - (k - half); ++i) {
                long long candidate = f[i] + b[length - i];
                if (candidate < best) {
                    best = candidate;
                    cut = i;
                }
            }
        }
        self(self, left, left + cut, half);
        self(self, left + cut, right, k - half);
    };
    split(split, 0, n, groups);
    return ends;
}

inline long long gondola_min_unfamiliarity(const std::vector<std::vector<int>>& u,
                                           int groups) {
    const int n = static_cast<int>(u.size());
    assert(groups >= 1 && groups <= n);
    return detail::monge_prefix_costs(n, groups, detail::GondolaCosts(u))[n];
}

}  // namespace course_ref
