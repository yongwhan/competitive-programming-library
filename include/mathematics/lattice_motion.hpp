// SPDX-License-Identifier: MIT
#ifndef CP_LATTICE_MOTION_HPP
#define CP_LATTICE_MOTION_HPP

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>

namespace cp {

struct ReflectedBallPosition {
    std::uint64_t row, column, turns;
};

inline ReflectedBallPosition reflected_ball_position(
        std::uint64_t rows, std::uint64_t cols, std::uint64_t steps) {
    assert(rows >= 2 && cols >= 2);
    const auto h = rows - 1, w = cols - 1;
    const auto fold = [steps](auto extent) {
        const auto residue = steps % (2 * extent);
        return std::min(residue, 2 * extent - residue);
    };
    return {fold(h), fold(w), steps / h + steps / w - steps / std::lcm(h, w)};
}

struct ReflectedBallCycle {
    std::uint64_t steps, visited;
};

inline ReflectedBallCycle reflected_ball_cycle(std::uint64_t rows, std::uint64_t cols) {
    assert(rows >= 2 && cols >= 2);
    const auto h = rows - 1, w = cols - 1, g = std::gcd(h, w);
    const auto frequency = [period = 2 * g](std::uint64_t extent, std::uint64_t residue) -> std::uint64_t {
        return residue > extent ? 0 : (extent - residue) / period + 1;
    };
    // Two coordinates can be visited together exactly when their residues
    // modulo 2g agree up to reflection. The residues 0 and g are fixed points.
    const auto span = [&](auto extent) { return frequency(extent, 1) + frequency(extent, 2 * g - 1); };
    return {2 * std::lcm(h, w), frequency(h, std::uint64_t{0}) * frequency(w, std::uint64_t{0})
        + frequency(h, g) * frequency(w, g) + (g - 1) * span(h) * span(w)};
}

// Absolute coordinate displacement on an infinite chessboard.
inline std::uint64_t infinite_knight_distance(std::uint64_t x, std::uint64_t y) {
    if (x < y) std::swap(x, y);
    if (x == 1 && y == 0) return 3;
    if (x == 2 && y == 2) return 4;
    auto steps = std::max((x + 1) / 2, (x + y + 2) / 3);
    return steps + ((steps ^ (x + y)) & 1);
}

// Coordinates are zero-based.
inline std::uint64_t mex_grid_value(std::uint64_t row, std::uint64_t col) {
    return row ^ col;
}

}  // namespace cp
#endif
