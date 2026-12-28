// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/rollback_disjoint_set.hpp"
#include "data-structures/rollback_union_find.hpp"

struct VersionQuery {
    int type;
    std::size_t first;
    std::size_t second;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, count;
    if (!(std::cin >> vertices >> count)) {
        return 0;
    }
    // Node zero represents the initial version. Node i + 1 represents query i.
    std::vector<VersionQuery> queries(count + 1);
    std::vector<std::vector<std::size_t>> children(count + 1);
    for (std::size_t node = 1; node <= count; ++node) {
        int parent;
        auto& query = queries[node];
        std::cin >> query.type >> parent >> query.first >> query.second;
        children[static_cast<std::size_t>(parent + 1)].push_back(node);
    }

    struct Frame {
        std::size_t node;
        std::size_t next_child;
        std::size_t snapshot;
    };
    cp::RollbackUnionFind sets(vertices);
    std::vector<int> answers(count + 1, -1);
    std::vector<Frame> pending{{0, 0, sets.snapshot()}};
    while (!pending.empty()) {
        auto& frame = pending.back();
        if (frame.next_child == children[frame.node].size()) {
            sets.rollback(frame.snapshot);
            pending.pop_back();
            continue;
        }
        const auto child = children[frame.node][frame.next_child++];
        const auto snapshot = sets.snapshot();
        const auto& query = queries[child];
        if (query.type == 0) {
            sets.unite(query.first, query.second);
        } else {
            answers[child] = sets.find(query.first) == sets.find(query.second);
        }
        pending.push_back({child, 0, snapshot});
    }

    for (const auto answer : answers) {
        if (answer >= 0) {
            std::cout << answer << '\n';
        }
    }
}
