// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_action.hpp"
#include "trees/link_cut_tree.hpp"

struct Progression {
    std::int64_t first, step;
};

struct Route {
    std::int64_t cleared_times = 0;
    std::int64_t road_offsets = 0;
    std::int32_t roads = 0;
    std::int32_t length = 0;
};

constexpr std::int64_t modulus = 1'000'000'007;
constexpr std::int64_t inverse_two = (modulus + 1) / 2;

std::int64_t solve(std::size_t n, std::size_t q) {
    const auto combine = [](const Route& left, const Route& right) {
        return Route{(left.cleared_times + right.cleared_times) % modulus,
                     left.road_offsets + right.road_offsets + std::int64_t{left.length} * right.roads,
                     left.roads + right.roads, left.length + right.length};
    };
    const auto update = cp::make_position_dependent_lazy_action<Progression>(
        [](Progression tag, Route route, std::size_t) {
            route.cleared_times = (tag.first * route.roads + tag.step * route.road_offsets) % modulus;
            return route;
        },
        [](Progression newer, Progression) { return newer; },
        [](Progression tag, std::size_t offset) {
            return Progression{tag.first + static_cast<std::int64_t>(offset) * tag.step, tag.step};
        },
        [](Progression tag, std::size_t length) {
            return Progression{tag.first + (static_cast<std::int64_t>(length) - 1) * tag.step, -tag.step};
        });

    // Subdivide each road with a node. Only these nodes contribute clearance times.
    std::vector<Route> values(2 * n - 1, Route{0, 0, 1, 1});
    for (std::size_t v = 0; v < n; ++v) {
        values[v].roads = 0;
    }
    cp::LinkCutTree forest(values, Route{}, combine, update);
    std::vector<Route>().swap(values);
    for (std::size_t road = n; road < 2 * n - 1; ++road) {
        std::size_t u, v;
        std::cin >> u >> v;
        forest.link(u - 1, road);
        forest.link(road, v - 1);
    }

    // Doubled time increases by two per road while it snows. Road nodes
    // occupy offsets 1, 3, 5, ... along the path between intersections.
    std::int64_t time = 0, answer = 0;
    for (std::size_t i = 1; i <= q; ++i) {
        std::size_t u, v;
        int snowing;
        std::cin >> u >> v >> snowing;
        --u;
        --v;
        const auto route = forest.path_fold(u, v).value();
        auto removed = (time * route.roads - route.cleared_times) % modulus;
        if (removed < 0) {
            removed += modulus;
        }
        // Earlier roads in this journey add snow before later roads are cleared.
        removed = (removed * inverse_two + std::int64_t{snowing} * route.roads * (route.roads - 1) / 2)
                  % modulus;
        answer = (answer + static_cast<std::int64_t>(i) * removed) % modulus;
        forest.apply_path(u, v, {time - snowing, snowing});
        time = (time + 2LL * snowing * route.roads) % modulus;
    }
    return answer;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t cases;
    if (!(std::cin >> cases)) {
        return 0;
    }
    for (std::size_t i = 0; i < cases; ++i) {
        std::size_t n, q;
        std::cin >> n >> q;
        std::cout << solve(n, q) << '\n';
    }
}
