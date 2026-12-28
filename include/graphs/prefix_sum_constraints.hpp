// SPDX-License-Identifier: MIT
#ifndef CP_PREFIX_SUM_CONSTRAINTS_HPP
#define CP_PREFIX_SUM_CONSTRAINTS_HPP

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

struct SubarraySumConstraint {
    std::size_t begin, end;
    std::int64_t sum;
};

// The indices form half-open intervals. Intermediate potentials and differences
// must fit int64_t. Unconstrained connected components use independent origins.
inline std::optional<std::vector<std::int64_t>> realize_subarray_sums(
        std::size_t size, const std::vector<SubarraySumConstraint>& constraints) {
    using Edge = std::pair<std::size_t, std::int64_t>;
    std::vector<std::vector<Edge>> graph(size + 1);
    for (const auto& [left, right, sum] : constraints) {
        graph[left].emplace_back(right, sum);
        graph[right].emplace_back(left, -sum);
    }
    std::vector<std::int64_t> prefix(size + 1);
    std::vector<bool> seen(size + 1);
    std::vector<std::size_t> queue;
    for (std::size_t root = 0; root <= size; ++root) {
        if (seen[root]) continue;
        queue.clear();
        queue.push_back(root);
        seen[root] = true;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto v = queue[i];
            for (const auto& [to, delta] : graph[v]) {
                const auto next = prefix[v] + delta;
                if (!seen[to]) {
                    seen[to] = true;
                    prefix[to] = next;
                    queue.push_back(to);
                } else if (prefix[to] != next) return std::nullopt;
            }
        }
    }
    std::vector<std::int64_t> answer(size);
    for (std::size_t i = 0; i < size; ++i) answer[i] = prefix[i + 1] - prefix[i];
    return answer;
}

}  // namespace cp
#endif
