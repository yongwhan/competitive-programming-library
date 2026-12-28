// SPDX-License-Identifier: MIT
#ifndef CP_NEAREST_MANHATTAN_HPP
#define CP_NEAREST_MANHATTAN_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace cp {

// Distances from queries to the nearest given point. Coordinates and their
// reflected sums and distances must fit int64_t. At least one site is required.
inline std::vector<std::int64_t> nearest_manhattan_distances(
        const std::vector<std::pair<std::int64_t, std::int64_t>>& sites,
        const std::vector<std::pair<std::int64_t, std::int64_t>>& queries) {
    assert(!sites.empty());
    struct Event { std::int64_t x, y; std::size_t id; bool query; };
    const auto missing = std::numeric_limits<std::int64_t>::lowest();
    std::vector<std::int64_t> result(queries.size(), std::numeric_limits<std::int64_t>::max());
    std::vector<std::int64_t> ys;
    std::vector<Event> events;
    ys.reserve(sites.size());
    events.reserve(sites.size() + queries.size());
    for (int sx : {-1, 1}) for (int sy : {-1, 1}) {
        ys.clear();
        events.clear();
        for (const auto& [x, y] : sites) {
            events.push_back({sx * x, sy * y, 0, false});
            ys.push_back(sy * y);
        }
        for (std::size_t i = 0; i < queries.size(); ++i) {
            events.push_back({sx * queries[i].first, sy * queries[i].second, i, true});
        }
        std::sort(ys.begin(), ys.end());
        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
            return a.x != b.x ? a.x < b.x : a.query < b.query;
        });
        std::vector<std::int64_t> tree(ys.size() + 1, missing);
        for (const auto& [x, y, id, query] : events) {
            if (query) {
                auto rank = static_cast<std::size_t>(std::upper_bound(ys.begin(), ys.end(), y) - ys.begin());
                auto best = missing;
                for (; rank != 0; rank &= rank - 1) best = std::max(best, tree[rank]);
                if (best != missing) result[id] = std::min(result[id], x + y - best);
            } else {
                auto rank = static_cast<std::size_t>(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()) + 1;
                for (; rank < tree.size(); rank += rank & (0 - rank)) tree[rank] = std::max(tree[rank], x + y);
            }
        }
    }
    return result;
}

}  // namespace cp
#endif
