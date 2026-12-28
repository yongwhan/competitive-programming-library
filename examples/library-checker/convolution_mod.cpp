// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/convolution_998244353.hpp"
#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) {
        return 0;
    }
    std::vector<std::uint32_t> first(n), second(m);
    for (auto& value : first) {
        std::cin >> value;
    }
    for (auto& value : second) {
        std::cin >> value;
    }
    const auto product = cp::convolution_998244353(first, second);
    for (std::size_t i = 0; i < product.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << product[i];
    }
    std::cout << '\n';
}
