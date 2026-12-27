// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/persistent_lazy_segment_tree.hpp"

struct Affine {
    std::int64_t scale, shift;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<std::int64_t> values(n);
    for (auto& value : values) {
        std::cin >> value;
    }
    constexpr std::int64_t mod = 998244353;
    const auto combine = [](auto a, auto b) { return (a + b) % mod; };
    const auto map = [](Affine action, std::int64_t sum, std::size_t length) {
        return (action.scale * sum + action.shift * static_cast<std::int64_t>(length)) % mod;
    };
    const auto compose = [](Affine newer, Affine older) {
        return Affine{newer.scale * older.scale % mod,
                      (newer.scale * older.shift + newer.shift) % mod};
    };
    cp::PersistentLazySegmentTree<std::int64_t, Affine, decltype(combine), decltype(map), decltype(compose)>
        tree(values, 0, combine, map, compose);
    std::vector<std::size_t> versions(q + 1, tree.initial_root());
    for (std::size_t i = 1; i <= q; ++i) {
        int type, version;
        std::size_t begin, end;
        std::cin >> type >> version;
        const auto root = versions[static_cast<std::size_t>(version + 1)];
        if (type == 0) {
            Affine action{};
            std::cin >> begin >> end >> action.scale >> action.shift;
            versions[i] = tree.apply(root, begin, end, action);
        } else if (type == 1) {
            int source;
            std::cin >> source >> begin >> end;
            versions[i] = tree.copy_range(root, versions[static_cast<std::size_t>(source + 1)], begin, end);
        } else {
            std::cin >> begin >> end;
            std::cout << tree.fold(root, begin, end) << '\n';
        }
    }
}
