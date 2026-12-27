// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/real_linear_system.hpp"
#include "mathematics/simplex.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    const int inf = 1'000'000'000;
    std::vector<std::vector<int>> dist(n, std::vector<int>(n));
    auto next = dist, id = dist;
    std::vector<long double> length;
    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) {
        int d;
        std::cin >> d;
        dist[u][v] = d < 0 ? inf : d;
        next[u][v] = v;
        if (d > 0) {
            id[u][v] = int(length.size());
            length.push_back(d);
        }
    }
    for (int k = 0; k < n; ++k)
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                if (dist[u][k] + dist[k][v] < dist[u][v]) {
                    dist[u][v] = dist[u][k] + dist[k][v];
                    next[u][v] = next[u][k];
                }
    auto route = [&](int u, int v) {
        std::vector<int> edges;
        while (u != v) {
            const int w = next[u][v];
            edges.push_back(id[u][w]);
            u = w;
        }
        return edges;
    };
    const auto roads = length.size();
    int observations;
    std::cin >> observations;
    cp::RealMatrix equations(observations, std::vector<long double>(roads + 1));
    for (auto& row : equations) {
        int u, v, time;
        std::cin >> u >> v >> time;
        for (int e : route(u, v)) row[e] = 1;
        row.back() = time - dist[u][v];
    }
    const auto reduced = cp::solve_real_system(std::move(equations), roads);
    if (!reduced) return 1;

    // Each road time is distance plus an excess between zero and distance.
    // The free variables are themselves road excesses, so they are nonnegative.
    const auto free = reduced->kernel.size();
    cp::RealMatrix constraints(2*roads, std::vector<long double>(free));
    std::vector<long double> limits(2*roads);
    for (std::size_t e = 0; e < roads; ++e) {
        limits[2*e] = length[e] - reduced->particular[e];
        limits[2*e+1] = reduced->particular[e];
        for (std::size_t j = 0; j < free; ++j) {
            constraints[2*e][j] = reduced->kernel[j][e];
            constraints[2*e+1][j] = -constraints[2*e][j];
        }
    }
    int queries;
    std::cin >> queries;
    std::cout << std::fixed << std::setprecision(9);
    while (queries--) {
        int u, v;
        std::cin >> u >> v;
        long double base = dist[u][v];
        std::vector<long double> objective(free);
        for (int e : route(u, v)) {
            base += reduced->particular[e];
            for (std::size_t j = 0; j < free; ++j) objective[j] += reduced->kernel[j][e];
        }
        const auto high = cp::simplex(constraints, limits, objective);
        for (auto& x : objective) x = -x;
        const auto low = cp::simplex(constraints, limits, objective);
        if (high.status != cp::LinearProgramStatus::optimal ||
            low.status != cp::LinearProgramStatus::optimal) return 1;
        std::cout << u << ' ' << v << ' ' << base-low.value << ' ' << base+high.value << '\n';
    }
}
