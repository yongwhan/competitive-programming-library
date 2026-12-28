// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>
#include <utility>
#include <unordered_set>

#include "data-structures/disjoint_set.hpp"

namespace {

std::pair<std::size_t, std::size_t> read_edge() {
    std::size_t a, b;
    std::cin >> a >> b;
    return {a - 1, b - 1};
}

template<class Range>
void print_list(const Range& values, int offset = 0) {
    bool first = true;
    for (const auto value : values) {
        if (!first) std::cout << ' ';
        std::cout << (value + offset);
        first = false;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::pair<std::size_t, std::size_t>> edges(m), removed(k);
    for (auto& edge : edges) edge = read_edge();
    const auto key = [n](std::size_t a, std::size_t b) {
        if (a > b) std::swap(a, b);
        return static_cast<std::uint64_t>(a) * n + b;
    };
    std::unordered_set<std::uint64_t> missing;
    missing.reserve(k);
    for (auto& edge : removed) {
        edge = read_edge();
        missing.insert(key(edge.first, edge.second));
    }
    cp::DisjointSet components(n);
    for (const auto& [a, b] : edges) if (missing.count(key(a, b)) == 0 && components.unite(a, b)) --n;
    std::vector<std::size_t> answer(k);
    while (k != 0) {
        --k;
        answer[k] = n;
        const auto [a, b] = removed[k];
        if (components.unite(a, b)) --n;
    }
    print_list(answer);
}
