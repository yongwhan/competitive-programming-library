// SPDX-License-Identifier: MIT
#ifndef CP_MARKED_TREE_QUERIES_HPP
#define CP_MARKED_TREE_QUERIES_HPP

#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#include "data-structures/sparse_table.hpp"
#include "trees/centroid_decomposition.hpp"
#include "trees/heavy_light.hpp"
#include "trees/lowest_common_ancestor.hpp"

namespace cp {

// Shortest walk between two vertices visiting at least one marked vertex.
class VisitAnyMarkedTreeVertex {
    struct Minimum {
        std::size_t operator()(std::size_t a, std::size_t b) const { return std::min(a, b); }
    };

    static std::vector<std::size_t> layout_distances(
            const AdjacencyList& tree, const std::vector<std::size_t>& marks, const HeavyLight& paths) {
        const auto distance = multi_source_breadth_first_distances(tree, marks);
        std::vector<std::size_t> values(tree.size());
        for (std::size_t v = 0; v < tree.size(); ++v) values[paths.position(v)] = *distance[v];
        return values;
    }

public:
    VisitAnyMarkedTreeVertex(const AdjacencyList& tree, const std::vector<std::size_t>& marks)
        : paths_(tree, 0), minimum_(layout_distances(tree, marks, paths_), Minimum{}) {}

    std::size_t distance(std::size_t a, std::size_t b) const {
        auto closest = std::numeric_limits<std::size_t>::max();
        paths_.for_each_path_segment(a, b, false, [&](const HeavyLight::Segment& segment) {
            closest = std::min(closest, minimum_.fold(segment.begin, segment.end));
        });
        return paths_.depth(a) + paths_.depth(b) - 2 * paths_.depth(paths_.lca(a, b)) + 2 * closest;
    }

private:
    HeavyLight paths_;
    SparseTable<std::size_t, Minimum> minimum_;
};

// Shortest walk between two vertices visiting all marked vertices.
class VisitAllMarkedTreeVertices {
public:
    VisitAllMarkedTreeVertices(const AdjacencyList& tree, const std::vector<std::size_t>& marks)
        : paths_(tree, 0), attachment_(tree.size(), tree.size()), distance_(tree.size()) {
        const auto n = tree.size();
        std::vector<bool> marked(n), removed(n);
        std::vector<std::size_t> degree(n), queue;
        for (auto v : marks) marked[v] = true;
        for (std::size_t v = 0; v < n; ++v) {
            degree[v] = tree[v].size();
            if (degree[v] <= 1 && !marked[v]) queue.push_back(v);
        }
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto v = queue[i];
            removed[v] = true;
            for (auto to : tree[v]) if (!removed[to] && --degree[to] == 1 && !marked[to]) {
                queue.push_back(to);
            }
        }
        core_edges_ = n - queue.size() - 1;
        queue.clear();
        for (std::size_t v = 0; v < n; ++v) if (!removed[v]) {
            attachment_[v] = v;
            queue.push_back(v);
        }
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto v = queue[i];
            for (auto to : tree[v]) if (attachment_[to] == n) {
                attachment_[to] = attachment_[v];
                distance_[to] = distance_[v] + 1;
                queue.push_back(to);
            }
        }
    }

    std::size_t distance(std::size_t a, std::size_t b) const {
        return 2 * core_edges_ + distance_[a] + distance_[b]
            - paths_.distance(attachment_[a], attachment_[b]);
    }

private:
    LowestCommonAncestor paths_;
    std::vector<std::size_t> attachment_, distance_;
    std::size_t core_edges_;
};

// Find a maximum subset of vertices at pairwise distance at least separation.
inline std::vector<std::size_t> maximum_separated_tree_vertices(
        const AdjacencyList& tree, std::size_t separation) {
    const auto n = tree.size();
    if (n == 0) return {};
    if (separation <= 1) {
        std::vector<std::size_t> result(n);
        std::iota(result.begin(), result.end(), 0);
        return result;
    }
    if (separation >= n) return {0};

    struct Entry { std::size_t vertex, parent, distance; };
    struct Ancestor { std::size_t centroid, distance; };
    std::size_t width = 1;
    for (auto size = n; size > 1; size /= 2) ++width;
    std::vector<Ancestor> ancestors(n * width);
    std::vector<std::size_t> count(n);
    std::vector<Entry> queue;
    queue.reserve(n);
    centroid_decomposition(tree, [&](std::size_t centroid, const std::vector<bool>& removed) {
        queue.clear();
        queue.push_back({centroid, n, 0});
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto [v, parent, distance] = queue[i];
            ancestors[v * width + count[v]++] = {centroid, distance};
            // An office this far from the centroid cannot conflict with
            // any vertex on a path through that centroid.
            if (distance + 1 == separation) continue;
            for (auto to : tree[v]) {
                if (to != parent && !removed[to]) queue.push_back({to, v, distance + 1});
            }
        }
    });
    queue.clear();
    queue.push_back({0, n, 0});
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const auto [v, parent, distance] = queue[i];
        for (auto to : tree[v]) if (to != parent) queue.push_back({to, v, distance + 1});
    }
    std::vector<std::size_t> closest(n, separation), result;
    for (auto it = queue.rbegin(); it != queue.rend(); ++it) {
        const auto vertex = it->vertex;
        const auto first = ancestors.begin() + vertex * width;
        const auto last = first + count[vertex];
        if (std::any_of(first, last, [&](const Ancestor& ancestor) {
            return closest[ancestor.centroid] < separation - ancestor.distance;
        })) continue;
        result.push_back(vertex);
        for (auto ancestor = first; ancestor != last; ++ancestor) {
            auto& best = closest[ancestor->centroid];
            best = std::min(best, ancestor->distance);
        }
    }
    return result;
}

}  // namespace cp
#endif
