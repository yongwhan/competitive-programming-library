// SPDX-License-Identifier: MIT
#ifndef CP_SLIDING_WINDOW_FOLDS_HPP
#define CP_SLIDING_WINDOW_FOLDS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>

#include "data-structures/aggregate_queue.hpp"

namespace cp {

// Emit the seed first, then (multiplier * previous + increment) % modulus.
class LinearCongruentialSequence {
public:
    LinearCongruentialSequence(std::uint32_t seed, std::uint32_t multiplier,
                               std::uint32_t increment, std::uint32_t modulus)
        : state_(seed), multiplier_(multiplier), increment_(increment), modulus_(modulus) {
        assert(modulus != 0);
    }

    std::uint32_t operator()() {
        const auto previous = state_;
        state_ = (std::uint64_t{multiplier_} * state_ + increment_) % modulus_;
        return previous;
    }

private:
    std::uint32_t state_, multiplier_, increment_, modulus_;
};

namespace window_fold_detail {

template<class Add, class Remove>
std::uint64_t xor_group_windows(std::size_t n, std::size_t k, LinearCongruentialSequence source,
                                Add add, Remove remove) {
    assert(1 <= k && k <= n);
    auto trailing = source;
    std::uint64_t fold = 0;
    for (std::size_t i = 0; i < k; ++i) fold = add(fold, source());
    auto result = fold;
    for (std::size_t i = k; i < n; ++i) {
        fold = add(remove(fold, trailing()), source());
        result ^= fold;
    }
    return result;
}

template<class Combine>
std::uint32_t xor_associative_windows(std::size_t n, std::size_t k, LinearCongruentialSequence source,
                                      std::uint32_t identity, Combine combine) {
    assert(1 <= k && k <= n);
    AggregateQueue<std::uint32_t, Combine> window(identity, combine);
    for (std::size_t i = 0; i < k; ++i) window.push(source());
    auto result = window.fold();
    for (std::size_t i = k; i < n; ++i) {
        window.pop();
        window.push(source());
        result ^= window.fold();
    }
    return result;
}

}  // namespace window_fold_detail

inline std::uint64_t xor_generated_window_sums(std::size_t n, std::size_t k, LinearCongruentialSequence source) {
    return window_fold_detail::xor_group_windows(n, k, source, std::plus<std::uint64_t>{},
                                                std::minus<std::uint64_t>{});
}

inline std::uint64_t xor_generated_window_xors(std::size_t n, std::size_t k, LinearCongruentialSequence source) {
    const std::bit_xor<std::uint64_t> combine;
    return window_fold_detail::xor_group_windows(n, k, source, combine, combine);
}

inline std::uint32_t xor_generated_window_minima(std::size_t n, std::size_t k, LinearCongruentialSequence source) {
    const auto minimum = [](std::uint32_t a, std::uint32_t b) { return std::min(a, b); };
    return window_fold_detail::xor_associative_windows(n, k, source, std::numeric_limits<std::uint32_t>::max(), minimum);
}

inline std::uint32_t xor_generated_window_ors(std::size_t n, std::size_t k, LinearCongruentialSequence source) {
    return window_fold_detail::xor_associative_windows(n, k, source, 0, std::bit_or<std::uint32_t>{});
}

}  // namespace cp
#endif
