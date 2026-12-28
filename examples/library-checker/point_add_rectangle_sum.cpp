// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/dense_fenwick_tree_2d.hpp"
#include "data-structures/fenwick_tree_2d.hpp"

struct PointUpdate {
    std::int64_t x, y, weight;
};

struct Query {
    int type;
    std::int64_t x, y, weight, x_end, y_end;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }

    std::vector<cp::FenwickTree2D::Point> locations;
    locations.reserve(count + queries);
    std::vector<PointUpdate> initial(count);
    for (auto& [x, y, weight] : initial) {
        std::cin >> x >> y >> weight;
        locations.emplace_back(x, y);
    }
    std::vector<Query> operations(queries);
    for (auto& query : operations) {
        std::cin >> query.type >> query.x >> query.y;
        if (query.type == 0) {
            std::cin >> query.weight;
            locations.emplace_back(query.x, query.y);
        } else {
            std::cin >> query.x_end >> query.y_end;
        }
    }

    cp::FenwickTree2D tree(std::move(locations));
    for (const auto& [x, y, weight] : initial) {
        tree.add(x, y, weight);
    }
    for (const auto& query : operations) {
        if (query.type == 0) {
            tree.add(query.x, query.y, query.weight);
        } else {
            std::cout << tree.rectangle_sum(query.x, query.y, query.x_end, query.y_end) << '\n';
        }
    }
}
