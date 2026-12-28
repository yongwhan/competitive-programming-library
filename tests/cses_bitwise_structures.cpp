// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <vector>

#include "mathematics/xor_basis.hpp"
#include "numerical-algorithms/mask_transforms.hpp"
#include "numerical-algorithms/xor_pyramid.hpp"
#include "sorting-searching/xor_subarrays.hpp"

void test_xor_basis() {
    cp::XorBasis basis;
    assert(basis.distinct_count() == 1 && basis.maximum_xor() == 0);
    assert(basis.insert(5));
    assert(basis.insert(6));
    assert(!basis.insert(3));
    assert(!basis.insert(0));
    assert(basis.distinct_count() == 4 && basis.maximum_xor() == 6);
    assert((basis.smallest_subset_xors(10) == std::vector<std::uint32_t>{0, 0, 0, 0, 3, 3, 3, 3, 5, 5}));
    assert(basis.smallest_subset_xors(20).size() == 16);
    assert(basis.smallest_subset_xors(0).empty());

    cp::XorBasis full;
    for (unsigned bit = 0; bit < 32; ++bit) full.insert(std::uint32_t{1} << bit);
    assert(full.distinct_count() == (std::uint64_t{1} << 32));
    assert(full.maximum_xor() == 0xffffffffu);
    for (int i = 0; i < 200; ++i) full.insert(0);
    assert(full.smallest_subset_xors(30) == std::vector<std::uint32_t>(30));
}

void test_mask_transforms() {
    assert(cp::prefix_set_bit_count(0) == 0);
    assert(cp::prefix_set_bit_count(7) == 12);
    assert(cp::prefix_set_bit_count(8) == 13);
    assert(cp::prefix_set_bit_count((std::uint64_t{1} << 50) - 1) == 50 * (std::uint64_t{1} << 49));
    std::vector<int> subsets{1, 2, 3, 4, 5}, supersets = subsets;
    cp::subset_zeta_sum(subsets);
    cp::superset_zeta_sum(supersets);
    assert((subsets == std::vector<int>{1, 3, 4, 10, 6}));
    assert((supersets == std::vector<int>{15, 6, 7, 4, 5}));
    assert((cp::exact_and_subset_counts<97>({1, 1, 0, 0, 2, 1}) ==
            std::vector<std::uint32_t>{22, 2, 0, 0, 6, 1}));
    assert((cp::exact_and_subset_counts<7>({10}) == std::vector<std::uint32_t>{1}));
    assert((cp::xor_autocorrelation_counts({2, 1, 1, 0}) == std::vector<std::int64_t>{6, 4, 4, 2}));
    const auto wide = cp::xor_autocorrelation_counts({100001, 100000});
    assert(wide[1] == 20'000'200'000LL);
}

void test_xor_subarrays() {
    assert(cp::maximum_subarray_xor({}) == 0);
    assert(cp::maximum_subarray_xor({0, 0}) == 0);
    assert(cp::maximum_subarray_xor({5, 1, 5, 9}) == 13);
    assert(cp::maximum_subarray_xor({0x80000000u, 0x7fffffffu}) == 0xffffffffu);
    assert(cp::distinct_subarray_xors({}).empty());
    assert((cp::distinct_subarray_xors({7}) == std::vector<std::uint32_t>{7}));
    assert((cp::distinct_subarray_xors({7, 7}) == std::vector<std::uint32_t>{0, 7}));
    assert((cp::distinct_subarray_xors({5, 1, 5, 9}) == std::vector<std::uint32_t>{1, 4, 5, 8, 9, 12, 13}));
}

void test_xor_pyramid() {
    const std::vector<std::uint32_t> bottom{2, 10, 5, 12, 9, 5, 1, 5};
    assert(cp::xor_pyramid_peak(bottom) == 9);
    assert((cp::xor_pyramid_diagonal(bottom) == std::vector<std::uint32_t>{2, 8, 7, 1, 11, 4, 15, 9}));
    assert((cp::xor_pyramid_row(bottom, 5) == std::vector<std::uint32_t>{1, 10, 5, 1, 8}));
    assert(cp::xor_pyramid_row(bottom, bottom.size()) == bottom);
    // Compare every row and leftmost entry against literal adjacent-XOR steps.
    for (std::size_t n = 1; n <= 40; ++n) {
        std::vector<std::uint32_t> source(n);
        for (std::size_t i = 0; i < n; ++i) source[i] = (i + 1) * (n + i);
        auto row = source;
        const auto diagonal = cp::xor_pyramid_diagonal(source);
        for (std::size_t width = n; width > 0; --width) {
            assert(cp::xor_pyramid_row(source, width) == row);
            assert(diagonal[n - width] == row[0]);
            for (std::size_t i = 1; i < row.size(); ++i) row[i - 1] ^= row[i];
            if (row.size() > 1) row.pop_back();
        }
        assert(cp::xor_pyramid_peak(source) == row[0]);
    }
}

int main() {
    test_xor_basis();
    test_mask_transforms();
    test_xor_subarrays();
    test_xor_pyramid();
}
