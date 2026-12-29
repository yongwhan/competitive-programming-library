// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree_2d.hpp"

namespace {
struct Rectangle {
    std::int64_t left, bottom, right, top, weight;
};

struct Query {
    int type;
    Rectangle data;
};
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<cp::FenwickTree2D::Point> sites;
    sites.reserve(4 * (n + q));
    const auto read_rectangle = [&](Rectangle& rectangle) {
        auto& [left, bottom, right, top, weight] = rectangle;
        std::cin >> left >> bottom >> right >> top >> weight;
        sites.emplace_back(left, bottom);
        sites.emplace_back(left, top);
        sites.emplace_back(right, bottom);
        sites.emplace_back(right, top);
    };
    std::vector<Rectangle> initial(n);
    for (auto& rectangle : initial) read_rectangle(rectangle);
    std::vector<Query> queries(q);
    for (auto& query : queries) {
        std::cin >> query.type;
        if (query.type == 0) read_rectangle(query.data);
        else std::cin >> query.data.left >> query.data.bottom;
    }

    cp::FenwickTree2D tree(std::move(sites));
    const auto add_rectangle = [&](const Rectangle& rectangle) {
        const auto [left, bottom, right, top, weight] = rectangle;
        tree.add(left, bottom, weight);
        tree.add(left, top, -weight);
        tree.add(right, bottom, -weight);
        tree.add(right, top, weight);
    };
    for (const auto& rectangle : initial) add_rectangle(rectangle);
    for (const auto& query : queries) {
        if (query.type == 0) {
            add_rectangle(query.data);
        } else {
            std::cout << tree.prefix_sum(query.data.left + 1, query.data.bottom + 1) << '\n';
        }
    }
}
