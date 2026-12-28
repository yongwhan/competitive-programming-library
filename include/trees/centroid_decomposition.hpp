// SPDX-License-Identifier: MIT
#ifndef CP_CENTROID_DECOMPOSITION_HPP
#define CP_CENTROID_DECOMPOSITION_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {

// Requires an undirected tree (or an empty graph). Calls visit(centroid, removed)
// before removing each centroid. Its active component is the one containing it
// after skipping vertices marked in removed.
template <class Visitor>
std::vector<std::size_t> centroid_decomposition(const AdjacencyList& tree, Visitor&& visit) {
    const auto count = tree.size();
    std::vector<std::size_t> centroid_parent(count, count);
    if (count == 0) {
        return centroid_parent;
    }

    std::vector<bool> removed(count);
    std::vector<std::size_t> parent(count), size(count), component;
    std::vector<std::pair<std::size_t, std::size_t>> pending{{0, count}};
    component.reserve(count);
    while (!pending.empty()) {
        const auto [seed, separator] = pending.back();
        pending.pop_back();

        component.clear();
        component.push_back(seed);
        parent[seed] = count;
        for (std::size_t i = 0; i < component.size(); ++i) {
            const auto vertex = component[i];
            size[vertex] = 1;
            for (const auto to : tree[vertex]) {
                assert(to < count);
                if (!removed[to] && to != parent[vertex]) {
                    parent[to] = vertex;
                    component.push_back(to);
                }
            }
        }
        for (std::size_t i = component.size(); i > 1; --i) {
            const auto vertex = component[i - 1];
            size[parent[vertex]] += size[vertex];
        }

        auto centroid = seed;
        const auto half = component.size() / 2;
        while (true) {
            const auto& neighbors = tree[centroid];
            const auto heavy = std::find_if(neighbors.begin(), neighbors.end(), [&](std::size_t to) {
                return !removed[to] && parent[to] == centroid && size[to] > half;
            });
            if (heavy == neighbors.end()) {
                break;
            }
            centroid = *heavy;
        }
        centroid_parent[centroid] = separator;
        visit(centroid, static_cast<const std::vector<bool>&>(removed));
        removed[centroid] = true;
        for (const auto to : tree[centroid]) {
            if (!removed[to]) {
                pending.emplace_back(to, centroid);
            }
        }
    }
    return centroid_parent;
}

// Counts unordered pairs of distinct vertices whose simple path has length k.
inline std::uint64_t count_tree_paths_at_distance(const AdjacencyList& tree, std::size_t k) {
    if (k == 0 || k >= tree.size()) {
        return 0;
    }
    struct BranchVertex {
        std::size_t vertex, parent, depth;
    };
    std::uint64_t answer = 0;
    std::vector<std::size_t> frequency(k + 1);
    std::vector<BranchVertex> branch;
    frequency[0] = 1;
    centroid_decomposition(tree, [&](std::size_t centroid, const std::vector<bool>& removed) {
        std::size_t deepest = 0;
        for (const auto to : tree[centroid]) {
            if (removed[to]) {
                continue;
            }
            branch.clear();
            branch.push_back({to, centroid, 1});
            for (std::size_t i = 0; i < branch.size(); ++i) {
                const auto [vertex, parent, depth] = branch[i];
                answer += frequency[k - depth];
                deepest = std::max(deepest, depth);
                if (depth == k) {
                    continue;
                }
                for (const auto child : tree[vertex]) {
                    if (child != parent && !removed[child]) {
                        branch.push_back({child, vertex, depth + 1});
                    }
                }
            }
            for (const auto& vertex : branch) {
                ++frequency[vertex.depth];
            }
        }
        std::fill_n(frequency.begin() + 1, deepest, 0);
    });
    return answer;
}

// Counts unordered pairs of distinct vertices with distance in [lower, upper].
inline std::uint64_t count_tree_paths_in_distance_range(
    const AdjacencyList& tree, std::size_t lower, std::size_t upper) {
    if (tree.size() < 2 || upper == 0 || lower > upper || lower >= tree.size()) {
        return 0;
    }
    upper = std::min(upper, tree.size() - 1);
    if (lower == upper) {
        return count_tree_paths_at_distance(tree, lower);
    }

    std::vector<std::size_t> total, group, prefix;
    const auto count_pairs = [&](const std::vector<std::size_t>& frequency) {
        prefix.resize(frequency.size() + 1);
        prefix[0] = 0;
        for (std::size_t depth = 0; depth < frequency.size(); ++depth) {
            prefix[depth + 1] = prefix[depth] + frequency[depth];
        }
        std::uint64_t result = 0;
        for (std::size_t depth = 0; depth < frequency.size() && depth <= upper / 2; ++depth) {
            const auto count = static_cast<std::uint64_t>(frequency[depth]);
            if (count == 0) continue;
            const auto first = std::max(depth, lower > depth ? lower - depth : 0);
            const auto last = std::min(frequency.size() - 1, upper - depth);
            if (first > last) continue;
            if (first == depth) {
                result += count * (count - 1) / 2;
                result += count * (prefix[last + 1] - prefix[depth + 1]);
            } else {
                result += count * (prefix[last + 1] - prefix[first]);
            }
        }
        return result;
    };

    struct BranchVertex {
        std::size_t vertex, parent, depth;
    };
    std::vector<BranchVertex> branch;
    std::uint64_t answer = 0;
    centroid_decomposition(tree, [&](std::size_t centroid, const std::vector<bool>& removed) {
        total.assign(1, 1);
        std::uint64_t same_branch = 0;
        for (const auto to : tree[centroid]) {
            if (removed[to]) continue;
            branch.clear();
            branch.push_back({to, centroid, 1});
            group.assign(1, 0);
            for (std::size_t i = 0; i < branch.size(); ++i) {
                const auto [vertex, parent, depth] = branch[i];
                if (depth == group.size()) group.push_back(0);
                ++group[depth];
                if (depth == upper) continue;
                for (const auto child : tree[vertex]) {
                    if (child != parent && !removed[child]) {
                        branch.push_back({child, vertex, depth + 1});
                    }
                }
            }
            if (total.size() < group.size()) total.resize(group.size(), 0);
            for (std::size_t depth = 1; depth < group.size(); ++depth) {
                total[depth] += group[depth];
            }
            same_branch += count_pairs(group);
        }
        // Same-branch paths will be counted when that component is processed.
        answer += count_pairs(total) - same_branch;
    });
    return answer;
}

}  // namespace cp

#endif
