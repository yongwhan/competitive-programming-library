// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "data-structures/segment_tree.hpp"

namespace {
constexpr std::uint64_t first_modulus = 1'000'000'007;
constexpr std::uint64_t second_modulus = 1'000'000'009;

struct Fingerprint {
    std::uint32_t first, second;

    bool operator==(const Fingerprint& other) const {
        return first == other.first && second == other.second;
    }
};

Fingerprint append(Fingerprint a, Fingerprint power, Fingerprint b) {
    return {
        static_cast<std::uint32_t>((std::uint64_t{a.first} * power.first + b.first) % first_modulus),
        static_cast<std::uint32_t>((std::uint64_t{a.second} * power.second + b.second) % second_modulus),
    };
}

struct Block {
    Fingerprint forward, reverse;
    std::size_t length;
};

Block single(char symbol) {
    const auto value = static_cast<std::uint32_t>(symbol - 'a' + 1);
    return {{value, value}, {value, value}, 1};
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, queries;
    std::string text;
    if (!(std::cin >> n >> queries >> text)) return 0;

    // Equality uses two polynomial fingerprints with independently selected bases.
    std::mt19937_64 rng(std::random_device{}());
    const Fingerprint base{
        std::uniform_int_distribution<std::uint32_t>(256, first_modulus - 2)(rng),
        std::uniform_int_distribution<std::uint32_t>(256, second_modulus - 2)(rng),
    };
    std::vector<Fingerprint> powers(n + 1, {1, 1});
    for (std::size_t i = 1; i <= n; ++i) powers[i] = append(powers[i - 1], base, {0, 0});
    std::vector<Block> blocks;
    blocks.reserve(n);
    for (char ch : text) blocks.push_back(single(ch));
    cp::SegmentTree tree(blocks, Block{}, [&](const Block& a, const Block& b) {
        return Block{append(a.forward, powers[b.length], b.forward),
                     append(b.reverse, powers[a.length], a.reverse), a.length + b.length};
    });

    while (queries--) {
        int type;
        std::size_t a;
        std::cin >> type >> a;
        if (type == 1) {
            char ch;
            std::cin >> ch;
            tree.set(a - 1, single(ch));
        } else {
            std::size_t b;
            std::cin >> b;
            const auto block = tree.fold(a - 1, b);
            std::cout << (block.forward == block.reverse ? "YES\n" : "NO\n");
        }
    }
}
