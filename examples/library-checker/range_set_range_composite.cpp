// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;
struct Affine {
    std::uint32_t scale, shift;
};

Affine compose(Affine first, Affine next) {
    return {static_cast<std::uint32_t>(std::uint64_t{next.scale} * first.scale % mod),
            static_cast<std::uint32_t>((std::uint64_t{next.scale} * first.shift + next.shift) % mod)};
}

Affine repeat(Affine f, std::size_t length) {
    // The padded tree only uses power-of-two segment lengths.
    while (length > 1) {
        f = compose(f, f);
        length /= 2;
    }
    return f;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, queries;
    if (!(std::cin >> n >> queries)) return 0;
    std::size_t padded = 1;
    while (padded < n) padded *= 2;
    const Affine identity{1, 0};
    std::vector<Affine> values(padded, identity);
    for (std::size_t i = 0; i < n; ++i) std::cin >> values[i].scale >> values[i].shift;

    const auto assign = [](Affine action, Affine, std::size_t length) { return repeat(action, length); };
    const auto replace = [](Affine newer, Affine) { return newer; };
    cp::LazySegmentTree<Affine, Affine, decltype(&compose), decltype(assign), decltype(replace)>
        tree(values, identity, compose, assign, replace);
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t left, right;
        std::cin >> type >> left >> right;
        if (type == 0) {
            Affine f;
            std::cin >> f.scale >> f.shift;
            tree.apply(left, right, f);
        } else {
            std::uint32_t x;
            std::cin >> x;
            const auto f = tree.fold(left, right);
            std::cout << (std::uint64_t{f.scale} * x + f.shift) % mod << '\n';
        }
    }
}
