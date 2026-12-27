// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SPARSE_TABLE_HPP
#define CP_PRINT_SPARSE_TABLE_HPP
#include <algorithm>
#include <vector>

namespace cp {
template<class T>
struct SparseTable {
    std::vector<std::vector<T>> row;

    explicit SparseTable(const std::vector<T>& a) : row{a} {
        int n = int(a.size());
        for (int k = 1, span = 1; span <= n / 2; ++k, span *= 2) {
            row.emplace_back(n - 2 * span + 1);
            auto& prev = row[k - 1];
            for (int i = 0; i < int(row[k].size()); ++i)
                row[k][i] = std::min(prev[i], prev[i + span]);
        }
    }

    T fold(int l, int r) const {
        int k = 31 - __builtin_clz(unsigned(r - l));
        return std::min(row[k][l], row[k][r - (1 << k)]);
    }
};
} // namespace cp
#endif
