// SPDX-License-Identifier: MIT

#include <cstdint>
#include <iostream>

#include "data-structures/aggregate_queue.hpp"

struct Affine {
    std::int64_t slope;
    std::int64_t intercept;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::int64_t modulus = 998244353;
    const auto compose = [](const Affine& first, const Affine& second) {
        return Affine{second.slope * first.slope % modulus,
                      (second.slope * first.intercept + second.intercept) % modulus};
    };
    cp::AggregateQueue functions(Affine{1, 0}, compose);
    int queries;
    std::cin >> queries;
    while (queries-- > 0) {
        int type;
        std::cin >> type;
        if (type == 0) {
            Affine function{};
            std::cin >> function.slope >> function.intercept;
            functions.push(function);
        } else if (type == 1) {
            functions.pop();
        } else {
            std::int64_t value;
            std::cin >> value;
            const auto function = functions.fold();
            std::cout << (function.slope * value + function.intercept) % modulus << '\n';
        }
    }
}
