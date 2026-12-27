// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <random>
#include <vector>

#include "data-structures/wavelet_matrix.hpp"
#include "graphs/offline_dynamic_connectivity.hpp"

namespace {

void test_wavelet_matrix() {
    const cp::WaveletMatrix<int> empty({});
    assert(empty.count(0, 0, 7) == 0 && empty.count_less(0, 0, 7) == 0);
    const cp::WaveletMatrix same(std::vector<int>(64, 4));
    assert(same.kth(0, 64, 63) == 4);
    assert(same.count(0, 64, 4) == 64 && same.count(0, 64, 3) == 0);
    assert(same.count_less(0, 64, 4) == 0 && same.count_less(0, 64, 5) == 64);
    std::mt19937 random(0x5291);
    for (std::size_t n : {2, 63, 64, 65, 128, 131, 512}) {
        std::vector<int> values(n);
        for (auto& value : values) {
            value = static_cast<int>(random() % 71) - 35;
        }
        values.front() = std::numeric_limits<int>::min();
        values.back() = std::numeric_limits<int>::max();
        const cp::WaveletMatrix matrix(values);
        assert(matrix.size() == n);
        assert(matrix.kth(0, n, 0) == values.front());
        assert(matrix.kth(0, n, n - 1) == values.back());
        assert(matrix.count_less(0, n, values.front()) == 0);
        assert(matrix.count_less(0, n, values.back()) == n - 1);
        for (int trial = 0; trial < 500; ++trial) {
            const auto a = random() % (n + 1);
            const auto b = random() % (n + 1);
            const auto begin = std::min(a, b);
            const auto end = std::max(a, b);
            std::vector<int> sorted(values.begin() + begin, values.begin() + end);
            std::sort(sorted.begin(), sorted.end());
            const auto value = static_cast<int>(random() % 81) - 40;
            assert(matrix.count(begin, end, value) == static_cast<std::size_t>(
                std::count(sorted.begin(), sorted.end(), value)));
            assert(matrix.count_less(begin, end, value) == static_cast<std::size_t>(
                std::lower_bound(sorted.begin(), sorted.end(), value) - sorted.begin()));
            if (begin != end) {
                const auto k = random() % sorted.size();
                assert(matrix.kth(begin, end, k) == sorted[k]);
            }
        }
    }
}

void test_offline_dynamic_connectivity() {
    cp::OfflineDynamicConnectivity empty(0, 0);
    empty.run([](std::size_t, const auto&) { assert(false); });
    const cp::OfflineDynamicConnectivity no_vertices(0, 3);
    no_vertices.run([](std::size_t, const auto& sets) { assert(sets.components() == 0); });

    struct Edge {
        std::size_t begin, end, a, b;
    };
    std::mt19937 random(0x7123);
    for (std::size_t trial = 1; trial <= 100; ++trial) {
        const auto n = trial % 9 + 1;
        const auto times = trial;
        cp::OfflineDynamicConnectivity connectivity(n, times);
        std::vector<Edge> edges;
        for (int i = 0; i < 45; ++i) {
            const auto a = random() % (times + 1);
            const auto b = random() % (times + 1);
            const Edge edge{std::min(a, b), std::max(a, b), random() % n, random() % n};
            edges.push_back(edge);
            connectivity.add_edge(edge.begin, edge.end, edge.a, edge.b);
        }
        for (int repeat = 0; repeat < 2; ++repeat) {
            std::size_t next = 0;
            connectivity.run([&](std::size_t time, const auto& sets) {
                assert(time == next++);
                std::vector<std::vector<bool>> reachable(n, std::vector<bool>(n));
                for (std::size_t a = 0; a < n; ++a) {
                    reachable[a][a] = true;
                }
                for (const auto& edge : edges) {
                    if (edge.begin <= time && time < edge.end) {
                        reachable[edge.a][edge.b] = reachable[edge.b][edge.a] = true;
                    }
                }
                for (std::size_t k = 0; k < n; ++k) {
                    for (std::size_t a = 0; a < n; ++a) {
                        for (std::size_t b = 0; b < n; ++b) {
                            reachable[a][b] = reachable[a][b] || (reachable[a][k] && reachable[k][b]);
                        }
                    }
                }
                std::size_t components = 0;
                for (std::size_t a = 0; a < n; ++a) {
                    components += std::find(reachable[a].begin(), reachable[a].end(), true)
                                  == reachable[a].begin() + a;
                    assert(sets.component_size(a) == static_cast<std::size_t>(
                        std::count(reachable[a].begin(), reachable[a].end(), true)));
                    for (std::size_t b = 0; b < n; ++b) {
                        assert((sets.find(a) == sets.find(b)) == reachable[a][b]);
                    }
                }
                assert(sets.components() == components);
            });
            assert(next == times);
        }
    }
}

void test_offline_dynamic_connectivity_at_scale() {
    constexpr std::size_t times = 100'001;
    cp::OfflineDynamicConnectivity chain(times, times);
    for (std::size_t time = 1; time < times; ++time) {
        chain.add_edge(time, times, time - 1, time);
    }
    std::size_t visits = 0;
    chain.run([&](std::size_t time, const auto& sets) {
        assert(sets.components() == times - time);
        ++visits;
    });
    assert(visits == times);
}

}  // namespace

int main() {
    test_wavelet_matrix();
    test_offline_dynamic_connectivity();
    test_offline_dynamic_connectivity_at_scale();
}
