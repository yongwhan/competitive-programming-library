// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_WAVELET_MATRIX_HPP
#define CP_PRINT_WAVELET_MATRIX_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using std::move;
using std::sort;
template<class T>
class WaveletMatrix {
    struct Level { std::vector<int> zeros; int count; };
    std::vector<T> values;
    std::vector<Level> levels;

public:
    explicit WaveletMatrix(const std::vector<T>& input) : values(input) {
        sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());
        std::vector<int> ranks, next(input.size());
        for (const auto& value : input) {
            ranks.push_back(std::lower_bound(values.begin(), values.end(), value) - values.begin());
        }
        int bit = 0;
        for (auto width = values.size(); width > 1; width = (width + 1) / 2) ++bit;
        while (bit--) {
            Level level{std::vector<int>(ranks.size() + 1), 0};
            for (std::size_t i = 0; i < ranks.size(); ++i) {
                level.zeros[i+1] = level.zeros[i] + ((ranks[i] >> bit & 1) == 0);
            }
            level.count = level.zeros.back();
            int zero = 0, one = level.count;
            for (int rank : ranks) next[rank >> bit & 1 ? one++ : zero++] = rank;
            ranks.swap(next);
            levels.push_back(move(level));
        }
    }

    T kth(int l, int r, int k) const {
        int rank = 0;
        for (const auto& level : levels) {
            int left = level.zeros[l], right = level.zeros[r];
            rank *= 2;
            if (k < right - left) { l = left; r = right; }
            else {
                k -= right - left;
                l += level.count - left;
                r += level.count - right;
                ++rank;
            }
        }
        return values[rank];
    }
};
} // namespace cp
#endif
