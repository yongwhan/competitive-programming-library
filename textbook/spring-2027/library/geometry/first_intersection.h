#pragma once
#include "point2.h"
#include <algorithm>
#include <iterator>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace cplib {
struct Segment { pt a, b; };

// Closed segments, including vertical and point segments. |coordinate| <= 1e9.
inline std::optional<std::pair<int, int>> intersecting_pair(
    std::vector<Segment> segments) {
    struct Order {
        using is_transparent = void;
        const std::vector<Segment>& segments;
        const long long& x;

        long long width(int i) const {
            return segments[i].b.x - segments[i].a.x;
        }
        __int128 numerator(int i) const {
            auto [a, b] = segments[i];
            return (__int128)a.y * (b.x - x) + (__int128)b.y * (x - a.x);
        }
        bool operator()(int i, int j) const {
            auto lhs = numerator(i) * width(j), rhs = numerator(j) * width(i);
            return lhs == rhs ? i < j : lhs < rhs;
        }
        struct Height { long long y; };
        bool operator()(int i, Height h) const {
            return numerator(i) < (__int128)h.y * width(i);
        }
        bool operator()(Height h, int i) const {
            return (__int128)h.y * width(i) < numerator(i);
        }
    };
    struct Event { long long x; int kind, id; };
    std::vector<Event> events;
    for (int i = 0; i < (int)segments.size(); ++i) {
        auto& [a, b] = segments[i];
        if (a.x > b.x || (a.x == b.x && a.y > b.y)) std::swap(a, b);
        events.push_back({a.x, a.x == b.x ? 1 : 0, i});
        if (a.x != b.x) events.push_back({b.x, 2, i});
    }
    std::sort(events.begin(), events.end(), [&](Event a, Event b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.kind != b.kind) return a.kind < b.kind;
        return segments[a.id].a.y < segments[b.id].a.y;
    });

    long long x = 0;
    Order order{segments, x};
    std::set<int, Order> active(order);
    auto meet = [&](int i, int j) {
        return seg_intersect(segments[i].a, segments[i].b,
                             segments[j].a, segments[j].b);
    };
    int previousVertical = -1;
    for (auto event : events) {
        if (event.x != x) previousVertical = -1;
        x = event.x;
        int i = event.id;
        if (event.kind == 0) {
            auto it = active.insert(i).first;
            auto above = std::next(it);
            if (above != active.end() && meet(i, *above)) return {{i, *above}};
            if (it != active.begin() && meet(i, *std::prev(it)))
                return {{i, *std::prev(it)}};
        } else if (event.kind == 1) {
            auto [a, b] = segments[i];
            auto it = active.lower_bound(Order::Height{a.y});
            if (it != active.end() && !order(Order::Height{b.y}, *it))
                return {{i, *it}};
            if (previousVertical >= 0 && a.y <= segments[previousVertical].b.y)
                return {{i, previousVertical}};
            previousVertical = i;
        } else {
            auto it = active.find(i);
            auto above = std::next(it);
            if (it != active.begin() && above != active.end()) {
                auto below = std::prev(it);
                if (meet(*below, *above)) return {{*below, *above}};
            }
            active.erase(it);
        }
    }
    return std::nullopt;
}
}  // namespace cplib
