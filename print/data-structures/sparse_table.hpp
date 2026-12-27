// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SPARSE_TABLE_HPP
#define CP_PRINT_SPARSE_TABLE_HPP
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
// The operation is associative and idempotent; query nonempty ranges.
template<class T, class Op>
class SparseTable {
    std::vector<std::size_t> log;
    std::vector<std::vector<T>> row;
    Op op;

public:
    SparseTable(const std::vector<T>& a, Op op) : log(a.size()+1), row{a}, op(op) {
        for (std::size_t i = 2; i <= a.size(); ++i) log[i] = log[i/2]+1;
        for (std::size_t step = 1; step <= a.size()/2; step *= 2) {
            const auto& previous = row.back();
            std::vector<T> next;
            for (std::size_t i = 0; i+step < previous.size(); ++i) {
                next.push_back(op(previous[i], previous[i+step]));
            }
            row.push_back(std::move(next));
        }
    }
    T fold(std::size_t l, std::size_t r) const {
        auto k = log[r-l];
        return op(row[k][l], row[k][r-(std::size_t{1} << k)]);
    }
};
} // namespace cp
#endif
