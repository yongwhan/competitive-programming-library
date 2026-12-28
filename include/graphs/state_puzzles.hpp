// SPDX-License-Identifier: MIT
#ifndef CP_STATE_PUZZLES_HPP
#define CP_STATE_PUZZLES_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace cp {

// On a 3x3 board containing 1..9, swap orthogonally adjacent cells.
inline int adjacent_board_swap_distance(const std::array<int, 9>& board) {
    using State = std::uint64_t;
    State source = 0, target = 0;
    std::vector<std::pair<unsigned, unsigned>> neighbors;
    for (unsigned i = 0; i < 9; ++i) {
        source |= static_cast<State>(board[i]) << (4 * i);
        target |= static_cast<State>(i + 1) << (4 * i);
        if (i % 3 != 2) neighbors.emplace_back(4 * i, 4 * (i + 1));
        if (i / 3 != 2) neighbors.emplace_back(4 * i, 4 * (i + 3));
    }
    if (source == target) return 0;
    std::vector<State> frontier{source}, opposite{target}, next;
    std::unordered_map<State, int> first{{source, 0}}, second{{target, 0}};
    while (!frontier.empty() && !opposite.empty()) {
        if (frontier.size() > opposite.size()) {
            frontier.swap(opposite);
            first.swap(second);
        }
        next.clear();
        int match = std::numeric_limits<int>::max();
        for (auto state : frontier) {
            const auto depth = first.at(state) + 1;
            for (const auto& [a, b] : neighbors) {
                const auto difference = (state >> a ^ state >> b) & 15;
                const auto step = state ^ (difference << a) ^ (difference << b);
                if (!first.emplace(step, depth).second) continue;
                const auto across = second.find(step);
                if (across != second.end()) match = std::min(match, depth + across->second);
                next.push_back(step);
            }
        }
        if (match != std::numeric_limits<int>::max()) return match;
        frontier.swap(next);
    }
    return -1;
}

namespace state_puzzle_detail {

inline bool letters_sorted(std::string_view state) {
    bool found_b = false;
    for (char value : state) {
        if (value == 'B') found_b = true;
        if (value == 'A' && found_b) return false;
    }
    return true;
}

inline std::optional<std::vector<std::string>> small_letter_game(const std::string& initial) {
    std::vector<std::string> queue{initial};
    std::unordered_map<std::string, std::string> predecessor{{initial, ""}};
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const auto current = queue[i];
        if (letters_sorted(current)) {
            std::vector<std::string> path;
            for (auto state = current; state != initial; state = predecessor.at(state)) path.push_back(state);
            std::reverse(path.begin(), path.end());
            return path;
        }
        const auto empty = current.find('.');
        for (std::size_t from = 0; from + 1 < current.size(); ++from) {
            if (current[from] == '.' || current[from + 1] == '.') continue;
            auto state = current;
            std::swap(state[empty], state[from]);
            std::swap(state[empty + 1], state[from + 1]);
            if (predecessor.emplace(state, current).second) queue.push_back(std::move(state));
        }
    }
    return std::nullopt;
}

}  // namespace state_puzzle_detail

// A and B appear equally often, and exactly two adjacent boxes are empty.
inline std::optional<std::vector<std::string>> sort_letter_pairs(std::string state) {
    if (state.size() <= 8) return state_puzzle_detail::small_letter_game(state);
    std::vector<std::string> path;
    if (state_puzzle_detail::letters_sorted(state)) return path;
    const auto end = state.size() - 2;
    auto empty = state.find('.');
    const auto move = [&](std::size_t from) {
        assert(from + 1 < state.size() && state[from] != '.' && state[from + 1] != '.');
        std::swap(state[empty], state[from]);
        std::swap(state[empty + 1], state[from + 1]);
        empty = from;
        path.push_back(state);
    };
    if (empty == end - 1) move(0);
    if (empty != end) move(end);
    while (!state_puzzle_detail::letters_sorted(state)) {
        const auto misplaced = state.find('B');
        const auto replacement = state.find('A', misplaced + 2);
        if (replacement == std::string::npos) {
            // The only misplaced A is immediately after the first B.
            move(misplaced + 1);
            move(end - 1);
            move(misplaced);
        } else if (replacement + 1 == end) {
            // The replacement is the last letter before the two empty cells.
            move(misplaced);
            move(replacement);
            if (!state_puzzle_detail::letters_sorted(state)) {
                move(end / 2);
                move(end);
            }
        } else {
            move(misplaced);
            move(replacement);
            move(end);
        }
    }
    return path;
}

enum class WaterMove { fill_a, fill_b, empty_a, empty_b, a_to_b, b_to_a };

struct WaterPlan {
    std::uint64_t cost;
    std::vector<WaterMove> moves;
};

inline bool can_measure_in_first(std::uint64_t a, std::uint64_t b, std::uint64_t target) {
    assert(a > 0 && b > 0);
    return target <= a && target % std::gcd(a, b) == 0;
}

// Fill, empty, or pour to exhaustion. Cost is the amount moved, not the move count.
inline std::optional<WaterPlan> minimum_water_movement(unsigned a, unsigned b, unsigned target) {
    if (!can_measure_in_first(a, b, target)) return std::nullopt;
    using Amounts = std::pair<unsigned, unsigned>;
    const auto stride = std::size_t{b} + 1;
    const auto index = [&](unsigned x, unsigned y) -> std::size_t {
        if (x == 0) return y;
        if (x == a) return stride + y;
        assert(y == 0 || y == b);
        return 2 * stride + 2 * (x - 1) + (y != 0);
    };
    std::vector<Amounts> states;
    for (unsigned x : {0u, a}) for (unsigned y = 0; y <= b; ++y) states.emplace_back(x, y);
    for (unsigned x = 1; x < a; ++x) for (unsigned y : {0u, b}) states.emplace_back(x, y);

    using Entry = std::pair<std::uint64_t, std::size_t>;
    const auto n = states.size();
    std::vector<std::uint64_t> distance(n, std::numeric_limits<std::uint64_t>::max());
    std::vector<std::size_t> previous(n, n);
    std::vector<WaterMove> used(n);
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    distance[0] = 0;
    pending.emplace(0, 0);
    while (!pending.empty()) {
        const auto current = pending.top();
        pending.pop();
        const auto cost = current.first;
        const auto v = current.second;
        if (cost != distance[v]) continue;
        const auto [x, y] = states[v];
        if (x == target) {
            WaterPlan answer{cost, {}};
            for (auto at = v; at != 0; at = previous[at]) answer.moves.push_back(used[at]);
            std::reverse(answer.moves.begin(), answer.moves.end());
            return answer;
        }
        const auto relax = [&](unsigned nx, unsigned ny, unsigned moved, WaterMove operation) {
            if (moved == 0) return;
            const auto to = index(nx, ny);
            if (cost + moved >= distance[to]) return;
            distance[to] = cost + moved;
            previous[to] = v;
            used[to] = operation;
            pending.emplace(distance[to], to);
        };
        relax(a, y, a - x, WaterMove::fill_a);
        relax(x, b, b - y, WaterMove::fill_b);
        relax(0, y, x, WaterMove::empty_a);
        relax(x, 0, y, WaterMove::empty_b);
        const auto left = std::min(x, b - y), right = std::min(y, a - x);
        relax(x - left, y + left, left, WaterMove::a_to_b);
        relax(x + right, y - right, right, WaterMove::b_to_a);
    }
    return std::nullopt;
}

}  // namespace cp
#endif
