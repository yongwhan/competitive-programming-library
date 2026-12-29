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

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, queries;
    if (!(std::cin >> n >> queries)) return 0;
    std::size_t padded = 1, height = 0;
    while (padded < n) {
        padded *= 2;
        ++height;
    }
    const Affine identity{1, 0};
    std::vector<Affine> values(padded, identity);
    for (std::size_t i = 0; i < n; ++i) std::cin >> values[i].scale >> values[i].shift;

    // Cache the powers of each assignment once. Every node has a power-of-two length.
    std::vector<std::size_t> exponent(padded + 1);
    for (std::size_t i = 0; i <= height; ++i) exponent[std::size_t{1} << i] = i;
    std::vector<Affine> powers;
    powers.reserve(queries * (height + 1));
    const auto assign = [&](std::size_t offset, Affine, std::size_t length) {
        return powers[offset + exponent[length]];
    };
    const auto replace = [](std::size_t newer, std::size_t) { return newer; };
    cp::LazySegmentTree<Affine, std::size_t, decltype(&compose), decltype(assign), decltype(replace)>
        tree(values, identity, compose, assign, replace);
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t left, right;
        std::cin >> type >> left >> right;
        if (type == 0) {
            Affine f;
            std::cin >> f.scale >> f.shift;
            const auto offset = powers.size();
            powers.push_back(f);
            for (std::size_t j = 0; j < height; ++j) {
                f = compose(f, f);
                powers.push_back(f);
            }
            tree.apply(left, right, offset);
        } else {
            std::uint32_t x;
            std::cin >> x;
            const auto f = tree.fold(left, right);
            std::cout << (std::uint64_t{f.scale} * x + f.shift) % mod << '\n';
        }
    }
}
