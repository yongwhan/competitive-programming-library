// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/wavelet_matrix.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t length, queries;
    if (!(std::cin >> length >> queries)) {
        return 0;
    }
    std::vector<std::int64_t> values(length);
    for (auto& value : values) {
        std::cin >> value;
    }
    const cp::WaveletMatrix matrix(values);
    for (std::size_t i = 0; i < queries; ++i) {
        std::size_t begin, end;
        std::int64_t value;
        std::cin >> begin >> end >> value;
        std::cout << matrix.count(begin, end, value) << '\n';
    }
}
