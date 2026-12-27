// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include "graphs/general_weighted_matching.hpp"

namespace {

void test_weighted_blossom() {
    cp::GeneralWeightedMatching matching(5);
    matching.add_edge(0, 1, 9);
    matching.add_edge(1, 2, 9);
    matching.add_edge(2, 0, 9);
    matching.add_edge(0, 3, 8);
    matching.add_edge(1, 4, 7);
    matching.add_edge(0, 3, 1);
    matching.add_edge(2, 2, 100);
    matching.add_edge(3, 4, -10);

    const auto [weight, partner] = matching.solve();
    assert(weight == 17);
    assert((partner == std::vector<int>{3, 2, 1, 0, -1}));

    matching.add_edge(0, 3, 3'000'000'000LL);
    assert(matching.solve().first == 3'000'000'009LL);
    assert(cp::GeneralWeightedMatching(0).solve().second.empty());
}

void test_weighted_blossom_against_subsets() {
    std::mt19937 random(2138);
    for (int test = 0; test < 4000; ++test) {
        const int n = 1 + int(random() % 11);
        const int density = int(random() % 101);
        cp::GeneralWeightedMatching matching(n);
        std::vector<std::vector<std::int64_t>> weights(n, std::vector<std::int64_t>(n));
        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v) {
            if (int(random() % 100) >= density) continue;
            const int weight = int(random() % (test % 2 ? 11 : 101)) - 5;
            matching.add_edge(u, v, weight);
            weights[u][v] = weights[v][u] = std::max(0, weight);
        }
        std::vector<std::int64_t> optimum(1 << n);
        for (int mask = 1; mask < (1 << n); ++mask) {
            int u = 0;
            while (!(mask & (1 << u))) ++u;
            const int rest = mask ^ (1 << u);
            optimum[mask] = optimum[rest];
            for (int v = u + 1; v < n; ++v)
                if (rest & (1 << v))
                    optimum[mask] = std::max(optimum[mask],
                                            optimum[rest ^ (1 << v)] + weights[u][v]);
        }
        const auto [weight, partner] = matching.solve();
        std::int64_t sum = 0;
        assert(int(partner.size()) == n && weight == optimum.back());
        for (int u = 0; u < n; ++u) {
            const int v = partner[u];
            if (v == -1) continue;
            assert(v >= 0 && v < n && u != v);
            assert(partner[v] == u && weights[u][v] > 0);
            if (u < v) sum += weights[u][v];
        }
        assert(sum == weight);
    }
}

} // namespace

int main() {
    test_weighted_blossom();
    test_weighted_blossom_against_subsets();
}
