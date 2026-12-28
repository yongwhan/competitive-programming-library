// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>

int main() {
    std::mt19937 random(1309);
    using Cap = std::uint64_t;
    constexpr int n = 7;
    for (int trial = 0; trial < 240; ++trial) {
        cp::FlowNetwork flow(n);
        Cap cap[n][n]{};
        for (int i = 0; i < trial % 100; ++i) {
            int u = random() % n, v = random() % n;
            Cap c = random() % 100;
            cap[u][v] += c;
            flow.add_arc(u, v, c);
        }
        Cap best = std::numeric_limits<Cap>::max();
        for (int mask = 1; mask < (1 << (n - 1)); mask += 2) {
            Cap cut = 0;
            for (int u = 0; u < n; ++u) if (mask >> u & 1) {
                for (int v = 0; v < n; ++v) if (!(mask >> v & 1)) cut += cap[u][v];
            }
            if (cut < best) best = cut;
        }
        assert(flow.send(0, n - 1, best / 2) == best / 2);
        assert(flow.send(0, n - 1) == best - best / 2);
        const auto level = flow.levels(0);
        assert(level[n - 1] < 0);
        Cap witness = 0;
        for (int u = 0; u < n; ++u) if (level[u] >= 0) {
            for (int v = 0; v < n; ++v) if (level[v] < 0) witness += cap[u][v];
        }
        assert(witness == best && flow.send(0, n - 1) == 0);
    }
    constexpr int sink = 150'000;
    const auto largest = std::numeric_limits<Cap>::max();
    cp::FlowNetwork deep(sink + 1);
    for (int u = 0; u < sink; ++u) deep.add_arc(u, u + 1, largest);
    assert(deep.send(0, sink) == largest);
    assert(deep.levels(0)[sink] == -1);
}
