// SPDX-License-Identifier: MIT
#ifndef CP_RECTANGULAR_HAMILTON_PATH_HPP
#define CP_RECTANGULAR_HAMILTON_PATH_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

namespace cp {
namespace rectangular_hamilton_detail {

using Cell = std::array<int, 2>;

struct Rectangle {
    Cell low, high;

    int size(int axis) const { return high[axis] - low[axis]; }
    bool contains(Cell cell) const {
        return low[0] <= cell[0] && cell[0] < high[0]
            && low[1] <= cell[1] && cell[1] < high[1];
    }
    int color(Cell cell) const { return (cell[0] - low[0] + cell[1] - low[1]) % 2; }
};

// Itai–Papadimitriou–Szwarcfiter endpoint characterization (Theorem 3.2).
inline bool possible(const Rectangle& rect, Cell start, Cell finish) {
    if (!rect.contains(start) || !rect.contains(finish)) return false;
    const int axis = rect.size(0) > rect.size(1) ? 0 : 1;
    const int other = 1 - axis;
    const int length = rect.size(axis), width = rect.size(other);
    if (length == 1) return true;
    if (start == finish) return false;
    const int first_color = rect.color(start), last_color = rect.color(finish);
    const bool odd_area = (length % 2 != 0 && width % 2 != 0);
    if (odd_area ? (first_color != 0 || last_color != 0) : first_color == last_color) return false;
    if (width == 1) {
        return std::min(start[axis], finish[axis]) == rect.low[axis]
            && std::max(start[axis], finish[axis]) == rect.high[axis] - 1;
    }
    if (width == 2 && start[axis] == finish[axis]) {
        if (start[axis] != rect.low[axis] && start[axis] != rect.high[axis] - 1) return false;
    }
    if (width == 3 && length % 2 == 0) {
        // The odd endpoint is on the left in the forbidden orientations.
        // Mirroring the long axis exchanges colors because its length is even.
        if (first_color == 0) std::swap(start, finish);
        return !(start[axis] + 1 < finish[axis] ||
                 (start[axis] < finish[axis] && start[other] == rect.low[other] + 1));
    }
    return true;
}

inline std::vector<Cell> line_path(const Rectangle& rect, Cell start, Cell finish) {
    std::vector<Cell> result{start};
    const int axis = rect.size(0) == 1 ? 1 : 0;
    const int step = start[axis] < finish[axis] ? 1 : -1;
    while (start != finish) {
        start[axis] += step;
        result.push_back(start);
    }
    return result;
}

// Every irreducible problem fits in 4x5 (or its transpose). Use a bounded
// search so those few cases need no hand-maintained path table.
inline bool small_path(const Rectangle& rect, Cell finish, std::uint32_t remaining,
                       std::vector<Cell>& path) {
    const Cell last = path.back();
    if (last == finish) return remaining == 0;
    constexpr Cell moves[] = {{{1, 0}}, {{-1, 0}}, {{0, 1}}, {{0, -1}}};
    for (const auto& move : moves) {
        const Cell next{last[0] + move[0], last[1] + move[1]};
        if (!rect.contains(next)) continue;
        const int index = (next[0] - rect.low[0]) * rect.size(1) + next[1] - rect.low[1];
        const auto bit = std::uint32_t{1} << index;
        if ((remaining & bit) == 0) continue;
        path.push_back(next);
        if (small_path(rect, finish, remaining ^ bit, path)) return true;
        path.pop_back();
    }
    return false;
}

inline void insert_strip(std::vector<Cell>& path, const Rectangle& strip, int axis, int side) {
    const int other = 1 - axis;
    const int width = strip.size(other);
    const int near = side == 0 ? strip.high[axis] - 1 : strip.low[axis];
    const int far = side == 0 ? near - 1 : near + 1;
    const int boundary = side == 0 ? near + 1 : near - 1;
    for (std::size_t i = 1; i < path.size(); ++i) {
        if (path[i - 1][axis] != boundary || path[i][axis] != boundary) continue;
        // Number the 2 x width strip around its cycle, starting on the near
        // edge. Replace the boundary edge with the long arc of this cycle.
        const int from = path[i - 1][other] - strip.low[other];
        const int to = path[i][other] - strip.low[other];
        const int step = from < to ? 2 * width - 1 : 1;
        std::vector<Cell> detour;
        detour.reserve(2 * width);
        for (int at = from;; at = (at + step) % (2 * width)) {
            Cell cell{};
            cell[axis] = at < width ? near : far;
            cell[other] = strip.low[other] + (at < width ? at : 2 * width - 1 - at);
            detour.push_back(cell);
            if (at == to) break;
        }
        path.insert(path.begin() + static_cast<std::ptrdiff_t>(i), detour.begin(), detour.end());
        return;
    }
    throw std::logic_error("strip is missing its connecting boundary edge");
}

inline std::vector<Cell> construct(const Rectangle& rect, Cell start, Cell finish) {
    if (rect.size(0) == 1 || rect.size(1) == 1) return line_path(rect, start, finish);

    for (int axis : {0, 1}) {
        if (rect.size(axis) <= 2) continue;
        for (int side : {0, 1}) {
            Rectangle inner = rect, strip = rect;
            if (side == 0) {
                inner.low[axis] += 2;
                strip.high[axis] = inner.low[axis];
            } else {
                inner.high[axis] -= 2;
                strip.low[axis] = inner.high[axis];
            }
            if (possible(inner, start, finish)) {
                auto path = construct(inner, start, finish);
                insert_strip(path, strip, axis, side);
                return path;
            }
        }
    }

    for (int axis : {0, 1}) {
        const int other = 1 - axis;
        const bool forward = start[axis] < finish[axis];
        for (int cut = std::min(start[axis], finish[axis]) + 1;
             cut <= std::max(start[axis], finish[axis]); ++cut) {
            Rectangle first = rect, second = rect;
            if (forward) {
                first.high[axis] = cut;
                second.low[axis] = cut;
            } else {
                first.low[axis] = cut;
                second.high[axis] = cut;
            }
            for (int position = rect.low[other]; position < rect.high[other]; ++position) {
                Cell exit{}, entry{};
                exit[axis] = cut - (forward ? 1 : 0);
                entry[axis] = cut - (forward ? 0 : 1);
                exit[other] = entry[other] = position;
                if (possible(first, start, exit) && possible(second, entry, finish)) {
                    auto path = construct(first, start, exit);
                    const auto rest = construct(second, entry, finish);
                    path.insert(path.end(), rest.begin(), rest.end());
                    return path;
                }
            }
        }
    }

    const int area = rect.size(0) * rect.size(1);
    if (area <= 20) {
        const int index = (start[0] - rect.low[0]) * rect.size(1) + start[1] - rect.low[1];
        const auto remaining = ((std::uint32_t{1} << area) - 1) ^ (std::uint32_t{1} << index);
        std::vector<Cell> path{start};
        if (small_path(rect, finish, remaining, path)) return path;
    }
    throw std::logic_error("acceptable rectangle has no path decomposition");
}

}  // namespace rectangular_hamilton_detail

// Return all cells in an orthogonal Hamiltonian path, including both endpoints.
// Coordinates are (row, column) and zero-based.
inline std::optional<std::vector<std::array<int, 2>>> rectangular_hamilton_path(
        int rows, int cols, std::array<int, 2> start, std::array<int, 2> finish) {
    const rectangular_hamilton_detail::Rectangle rect{{0, 0}, {rows, cols}};
    assert(rect.contains(start) && rect.contains(finish));
    if (!rectangular_hamilton_detail::possible(rect, start, finish)) return std::nullopt;
    return rectangular_hamilton_detail::construct(rect, start, finish);
}

}  // namespace cp
#endif
