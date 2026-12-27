// SPDX-License-Identifier: MIT
#ifndef CP_TREE_DISTANCE_SUMS_HPP
#define CP_TREE_DISTANCE_SUMS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "data-structures/fenwick_tree.hpp"
#include "trees/centroid_decomposition.hpp"

namespace cp {

// Point additions and sums over a half-open interval of distances in an unweighted tree.
class TreeDistanceSums {
public:
    explicit TreeDistanceSums(const AdjacencyList& tree) : paths_(tree.size()) {
        struct Step {
            std::size_t vertex, parent, distance;
        };
        std::vector<Step> branch;
        centroid_decomposition(tree, [&](std::size_t centroid, const std::vector<bool>& removed) {
            const auto total = buckets_.size();
            lengths_.push_back(1);
            paths_[centroid].push_back({total, no_branch, 0});
            for (const auto neighbor : tree[centroid]) {
                if (removed[neighbor]) {
                    continue;
                }
                // Buckets are assigned after this traversal. Reserve the total's index now.
                const auto subtract = lengths_.size();
                lengths_.push_back(1);
                branch.clear();
                branch.push_back({neighbor, centroid, 1});
                for (std::size_t i = 0; i < branch.size(); ++i) {
                    const auto [vertex, parent, distance] = branch[i];
                    lengths_[subtract] = std::max(lengths_[subtract], distance + 1);
                    paths_[vertex].push_back({total, subtract, distance});
                    for (const auto next : tree[vertex]) {
                        if (!removed[next] && next != parent) {
                            branch.push_back({next, vertex, distance + 1});
                        }
                    }
                }
                lengths_[total] = std::max(lengths_[total], lengths_[subtract]);
            }
            for (auto i = total; i < lengths_.size(); ++i) {
                buckets_.emplace_back(lengths_[i]);
            }
        });
    }

    void add(std::size_t vertex, std::int64_t delta) {
        assert(vertex < paths_.size());
        for (const auto& step : paths_[vertex]) {
            buckets_[step.total].add(step.distance, delta);
            if (step.subtract != no_branch) {
                buckets_[step.subtract].add(step.distance, delta);
            }
        }
    }

    std::int64_t sum(std::size_t vertex, std::size_t lower, std::size_t upper) const {
        assert(vertex < paths_.size() && lower <= upper);
        std::int64_t result = 0;
        for (const auto& step : paths_[vertex]) {
            if (upper <= step.distance) {
                continue;
            }
            const auto begin = lower > step.distance ? lower - step.distance : 0;
            const auto end = upper - step.distance;
            auto contribution = bucket_sum(step.total, begin, end);
            if (step.subtract != no_branch) {
                contribution -= bucket_sum(step.subtract, begin, end);
            }
            result += contribution;
        }
        return result;
    }

private:
    struct PathEntry {
        std::size_t total, subtract, distance;
    };
    static constexpr auto no_branch = static_cast<std::size_t>(-1);

    std::int64_t bucket_sum(std::size_t bucket, std::size_t begin, std::size_t end) const {
        return buckets_[bucket].range_sum(std::min(begin, lengths_[bucket]),
                                          std::min(end, lengths_[bucket]));
    }

    std::vector<std::vector<PathEntry>> paths_;
    std::vector<FenwickTree> buckets_;
    std::vector<std::size_t> lengths_;
};

}  // namespace cp
#endif
