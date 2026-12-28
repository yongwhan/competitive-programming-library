// SPDX-License-Identifier: MIT
#ifndef CP_SUBARRAY_SEARCH_HPP
#define CP_SUBARRAY_SEARCH_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <vector>

namespace cp {

struct DistinctSubarrayStats {
    std::int64_t count = 0;
    std::size_t longest = 0;
};

namespace subarray_detail {

inline std::vector<std::size_t> value_ranks(const std::vector<std::int64_t>& values) {
    auto ordered = values;
    std::sort(ordered.begin(), ordered.end());
    ordered.erase(std::unique(ordered.begin(), ordered.end()), ordered.end());
    std::vector<std::size_t> ranks;
    ranks.reserve(values.size());
    for (auto value : values) {
        ranks.push_back(std::lower_bound(ordered.begin(), ordered.end(), value) - ordered.begin());
    }
    return ranks;
}

}  // namespace subarray_detail

inline DistinctSubarrayStats all_distinct_subarrays(const std::vector<std::int64_t>& values) {
    const auto ranks = subarray_detail::value_ranks(values);
    std::vector<std::size_t> after_previous(values.size());
    DistinctSubarrayStats result;
    std::size_t left = 0;
    for (std::size_t right = 0; right < ranks.size(); ++right) {
        left = std::max(left, after_previous[ranks[right]]);
        after_previous[ranks[right]] = right + 1;
        const auto length = right - left + 1;
        result.count += static_cast<std::int64_t>(length);
        result.longest = std::max(result.longest, length);
    }
    return result;
}

inline std::int64_t subarrays_at_most_distinct(const std::vector<std::int64_t>& values,
                                             std::size_t limit) {
    const auto ranks = subarray_detail::value_ranks(values);
    std::vector<std::size_t> frequency(values.size());
    std::size_t left = 0, distinct = 0;
    std::int64_t count = 0;
    for (std::size_t right = 0; right < ranks.size(); ++right) {
        if (frequency[ranks[right]]++ == 0) ++distinct;
        while (distinct > limit) {
            if (--frequency[ranks[left++]] == 0) --distinct;
        }
        count += static_cast<std::int64_t>(right + 1 - left);
    }
    return count;
}

// Use the monotonicity of strictly positive values.
inline std::int64_t positive_subarrays_with_sum(const std::vector<std::int64_t>& values,
                                               std::int64_t target) {
    if (target <= 0) return 0;
    std::size_t left = 0;
    std::int64_t count = 0, sum = 0;
    for (auto value : values) {
        sum += value;
        while (sum > target) sum -= values[left++];
        if (sum == target) ++count;
    }
    return count;
}

inline std::int64_t subarrays_with_sum(const std::vector<std::int64_t>& values, std::int64_t target) {
    std::map<std::int64_t, std::int64_t> frequency{{0, 1}};
    std::int64_t sum = 0, result = 0;
    for (auto value : values) {
        sum += value;
        const auto needed = frequency.find(sum - target);
        if (needed != frequency.end()) result += needed->second;
        ++frequency[sum];
    }
    return result;
}

inline std::int64_t divisible_subarray_count(const std::vector<std::int64_t>& values, int modulus) {
    assert(modulus > 0);
    std::vector<std::int64_t> frequency(modulus);
    frequency[0] = 1;
    std::int64_t residue = 0, count = 0;
    for (auto value : values) {
        residue = (residue + value % modulus) % modulus;
        if (residue < 0) residue += modulus;
        count += frequency[residue]++;
    }
    return count;
}

inline std::int64_t maximum_nonempty_subarray_sum(const std::vector<std::int64_t>& values) {
    assert(!values.empty());
    auto best = std::numeric_limits<std::int64_t>::min();
    std::int64_t ending_here = 0;
    for (const auto value : values) {
        ending_here = std::max<std::int64_t>(ending_here, 0) + value;
        best = std::max(best, ending_here);
    }
    return best;
}

inline std::int64_t maximum_bounded_subarray_sum(const std::vector<std::int64_t>& values,
                                                 std::size_t shortest, std::size_t longest) {
    assert(1 <= shortest && shortest <= longest && longest <= values.size());
    std::vector<std::int64_t> prefix(values.size() + 1);
    for (std::size_t i = 0; i < values.size(); ++i) prefix[i + 1] = prefix[i] + values[i];
    auto best = std::numeric_limits<std::int64_t>::min();
    std::deque<std::size_t> minimum;
    for (auto end = shortest; end <= values.size(); ++end) {
        const auto incoming = end - shortest;
        const auto earliest = end > longest ? end - longest : 0;
        while (!minimum.empty() && minimum.front() < earliest) minimum.pop_front();
        while (!minimum.empty() && prefix[minimum.back()] >= prefix[incoming]) minimum.pop_back();
        minimum.push_back(incoming);
        best = std::max(best, prefix[end] - prefix[minimum.front()]);
    }
    return best;
}

}  // namespace cp
#endif
