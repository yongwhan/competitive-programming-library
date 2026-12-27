// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/li_chao_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    struct Operation {
        bool query = false;
        std::int64_t x = 0;
        std::int64_t left = 0, right = 0;
        cp::AffineLine line{};
    };
    std::size_t initial, operations;
    if (!(std::cin >> initial >> operations)) {
        return 0;
    }
    std::vector<Operation> events(initial + operations);
    std::vector<std::int64_t> coordinates;
    coordinates.reserve(operations);
    for (std::size_t i = 0; i < events.size(); ++i) {
        auto& operation = events[i];
        int type = 0;
        if (i >= initial) {
            std::cin >> type;
        }
        if (type == 1) {
            operation.query = true;
            std::cin >> operation.x;
            coordinates.push_back(operation.x);
        } else {
            std::cin >> operation.left >> operation.right;
            std::cin >> operation.line.slope >> operation.line.intercept;
        }
    }
    cp::LiChaoTree tree(std::move(coordinates));
    for (const auto& operation : events) {
        if (operation.query) {
            const auto result = tree.minimum(operation.x);
            if (result) {
                std::cout << *result << '\n';
            } else {
                std::cout << "INFINITY\n";
            }
        } else {
            tree.add_segment(operation.left, operation.right, operation.line);
        }
    }
}
