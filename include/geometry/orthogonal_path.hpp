// SPDX-License-Identifier: MIT
#ifndef CP_ORTHOGONAL_PATH_HPP
#define CP_ORTHOGONAL_PATH_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <queue>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

#include "data-structures/segment_tree.hpp"
#include "geometry/integer_point.hpp"

namespace cp {

namespace detail {

struct PathVisit {
    std::int64_t fixed, low, high;
    std::size_t step;
};

inline PathVisit path_visit(std::int64_t from, std::int64_t to, std::int64_t fixed,
                           std::size_t step) {
    return from < to ? PathVisit{fixed, from + 1, to, step}
                     : PathVisit{fixed, to, from - 1, step};
}

inline std::size_t first_parallel_repeat(std::vector<PathVisit>& visits, std::size_t best) {
    std::sort(visits.begin(), visits.end(), [](const PathVisit& a, const PathVisit& b) {
        return std::tie(a.fixed, a.low) < std::tie(b.fixed, b.low);
    });
    using Active = std::pair<std::size_t, std::int64_t>;
    for (std::size_t begin = 0; begin < visits.size();) {
        auto end = begin + 1;
        while (end < visits.size() && visits[end].fixed == visits[begin].fixed) ++end;
        if (end - begin > 1) {
            std::priority_queue<Active, std::vector<Active>, std::greater<>> active;
            for (auto i = begin; i < end; ++i) {
                const auto& visit = visits[i];
                if (visit.step >= best) continue;
                while (!active.empty() && active.top().second < visit.low) active.pop();
                if (!active.empty()) best = std::min(best, std::max(visit.step, active.top().first));
                active.emplace(visit.step, visit.high);
            }
        }
        begin = end;
    }
    return best;
}

// Find a perpendicular visit that intersects a strictly earlier parallel visit.
inline std::size_t first_perpendicular_repeat(const std::vector<PathVisit>& parallel,
                                               const std::vector<PathVisit>& perpendicular,
                                               std::size_t best) {
    enum class Kind { enter, query, leave };
    struct Event {
        std::int64_t coordinate;
        std::size_t row_or_visit, step;
        Kind kind;
    };
    std::vector<std::int64_t> rows;
    std::vector<Event> events;
    events.reserve(2 * parallel.size() + perpendicular.size());
    // Parallel visits are sorted by their fixed coordinate.
    for (const auto& visit : parallel) {
        if (visit.step >= best) continue;
        if (rows.empty() || rows.back() != visit.fixed) rows.push_back(visit.fixed);
        events.push_back({visit.low, rows.size() - 1, visit.step, Kind::enter});
        events.push_back({visit.high, rows.size() - 1, visit.step, Kind::leave});
    }
    if (rows.empty()) return best;
    for (std::size_t i = 0; i < perpendicular.size(); ++i) {
        const auto& visit = perpendicular[i];
        if (visit.step < best) events.push_back({visit.fixed, i, visit.step, Kind::query});
    }
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        return std::tie(a.coordinate, a.kind) < std::tie(b.coordinate, b.kind);
    });

    const auto absent = best;
    std::vector<std::set<std::size_t>> active(rows.size());
    const auto earliest = [](std::size_t a, std::size_t b) { return std::min(a, b); };
    SegmentTree minima(std::vector<std::size_t>(rows.size(), absent), absent, earliest);
    for (const auto& event : events) {
        if (event.kind == Kind::query) {
            if (event.step >= best) continue;
            const auto& visit = perpendicular[event.row_or_visit];
            const auto left = std::lower_bound(rows.begin(), rows.end(), visit.low) - rows.begin();
            const auto right = std::upper_bound(rows.begin(), rows.end(), visit.high) - rows.begin();
            if (minima.fold(left, right) < event.step) best = event.step;
        } else {
            auto& row = active[event.row_or_visit];
            if (event.kind == Kind::enter) {
                row.insert(event.step);
            } else {
                row.erase(event.step);
            }
            minima.set(event.row_or_visit, row.empty() ? absent : *row.begin());
        }
    }
    return best;
}

}  // namespace detail

// Length of an orthogonal walk up to its first repeated point.
// Adjacent vertices must differ on exactly one axis. Differences and total length
// must fit in signed 64 bits.
inline std::int64_t orthogonal_path_before_repeat(const std::vector<Point>& vertices) {
    if (vertices.size() < 2) return 0;
    std::vector<detail::PathVisit> horizontal, vertical;
    const auto origin = vertices.front();
    horizontal.push_back({origin.y, origin.x, origin.x, 0});
    auto end = vertices.size();
    for (std::size_t i = 1; i < vertices.size(); ++i) {
        const auto a = vertices[i - 1], b = vertices[i];
        assert((a.x == b.x) != (a.y == b.y));
        if (i > 1) {
            const auto previous = vertices[i - 2];
            const bool horizontal_reverse = a.y == b.y && a.y == previous.y &&
                                            ((a.x < b.x) != (previous.x < a.x));
            const bool vertical_reverse = a.x == b.x && a.x == previous.x &&
                                          ((a.y < b.y) != (previous.y < a.y));
            // An immediate reversal retraces a continuous interval from the turn.
            if (horizontal_reverse || vertical_reverse) {
                end = i;
                break;
            }
        }
        if (a.y == b.y) {
            horizontal.push_back(detail::path_visit(a.x, b.x, a.y, i));
        } else {
            vertical.push_back(detail::path_visit(a.y, b.y, a.x, i));
        }
    }
    auto best = detail::first_parallel_repeat(horizontal, end);
    best = detail::first_parallel_repeat(vertical, best);
    best = detail::first_perpendicular_repeat(horizontal, vertical, best);
    best = detail::first_perpendicular_repeat(vertical, horizontal, best);

    std::int64_t total = 0;
    for (std::size_t i = 1; i < best; ++i) {
        const auto a = vertices[i - 1], b = vertices[i];
        total += std::abs(b.x - a.x) + std::abs(b.y - a.y);
    }
    if (best == end) return total;

    const auto a = vertices[best - 1], b = vertices[best];
    const bool across = a.y == b.y;
    const auto from = across ? a.x : a.y;
    const auto to = across ? b.x : b.y;
    const auto visit = detail::path_visit(from, to, across ? a.y : a.x, best);
    const auto& parallel = across ? horizontal : vertical;
    const auto& perpendicular = across ? vertical : horizontal;
    auto distance = std::abs(to - from);
    for (const auto& earlier : parallel) {
        if (earlier.step >= best || earlier.fixed != visit.fixed) continue;
        const auto low = std::max(visit.low, earlier.low), high = std::min(visit.high, earlier.high);
        if (low <= high) distance = std::min(distance, from < to ? low - from : from - high);
    }
    for (const auto& earlier : perpendicular) {
        if (earlier.step < best && earlier.low <= visit.fixed && visit.fixed <= earlier.high &&
            visit.low <= earlier.fixed && earlier.fixed <= visit.high) {
            distance = std::min(distance, std::abs(earlier.fixed - from));
        }
    }
    return total + distance;
}

}  // namespace cp

#endif
