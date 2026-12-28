// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    std::vector<std::vector<std::size_t>> tree{{1,2},{0,3,4},{0,5},{1},{1},{2}};
    cp::HeavyPathLayout paths(tree, 0);
    assert(paths.lca(4,5) == 0);
    assert(paths.lca(3,4) == 1);
    assert(paths.lca(1,4) == 1);
    assert(paths.lca(5,5) == 5);
    const std::vector<std::vector<int>> same_tree{{1,2},{0,3,4},{0,5},{1},{1},{2}};
    cp::LCA rmq(same_tree, 0);
    for (int a = 0; a < int(same_tree.size()); ++a) {
        for (int b = 0; b < int(same_tree.size()); ++b) {
            assert(paths.lca(a,b) == std::size_t(rmq.get(a,b)));
        }
    }
    auto collect = [&](std::size_t a, std::size_t b, bool edges) {
        std::vector<std::size_t> vertices;
        paths.for_each_range(a,b,edges,[&](auto l, auto r) {
            assert(l < r);
            for (; l < r; ++l) vertices.push_back(paths.vertex_at(l));
        });
        std::sort(vertices.begin(),vertices.end());
        return vertices;
    };
    assert((collect(4,5,false) == std::vector<std::size_t>{0,1,2,4,5}));
    assert((collect(5,4,true) == std::vector<std::size_t>{1,2,4,5}));
    assert((collect(3,4,true) == std::vector<std::size_t>{3,4}));
    assert(collect(1,1,true).empty());
    auto [l,r] = paths.subtree(1);
    assert(r-l == 3 && paths.vertex_at(l) == 1);
}
