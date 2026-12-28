// SPDX-License-Identifier: MIT
#ifndef CP_MULTIPOINT_EVALUATION_HPP
#define CP_MULTIPOINT_EVALUATION_HPP

#include "numerical-algorithms/formal_power_series.hpp"
#include "numerical-algorithms/modular_convolution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
namespace detail {

class MultipointEvaluation {
public:
    using Coefficients = std::vector<std::uint32_t>;
    static constexpr auto modulus = ntt_prime_a;
    static constexpr std::size_t leaf_size = 16;

    explicit MultipointEvaluation(const Coefficients& points) : points_(points), values_(points.size()) {}

    Coefficients evaluate(const Coefficients& polynomial) {
        if (points_.size() <= leaf_size || polynomial.size() <= leaf_size) {
            evaluate_direct(polynomial, 0, points_.size());
        } else {
            build(0, points_.size());
            evaluate_node(0, 0, points_.size(), polynomial);
        }
        return std::move(values_);
    }

private:
    struct Node {
        Coefficients product;
        std::size_t right_child = 0;
    };

    static std::uint32_t subtract_product(std::uint32_t value, std::uint32_t factor,
                                          std::uint32_t coefficient) {
        const auto product = ntt_multiply<modulus>(factor, coefficient);
        return value >= product ? value - product : value + modulus - product;
    }

    static Coefficients remainder(const Coefficients& polynomial, const Coefficients& divisor) {
        if (polynomial.size() < divisor.size()) {
            return polynomial;
        }
        const auto degree = divisor.size() - 1;
        const auto quotient_size = polynomial.size() - degree;
        if (degree <= leaf_size || quotient_size <= leaf_size) {
            auto result = polynomial;
            for (std::size_t i = quotient_size; i-- > 0;) {
                const auto leading = result[i + degree];
                for (std::size_t j = 0; j < degree; ++j) {
                    result[i + j] = subtract_product(result[i + j], leading, divisor[j]);
                }
            }
            result.resize(degree);
            return result;
        }

        const Coefficients reversed_divisor(divisor.rbegin(),
                                            divisor.rbegin() + std::min(divisor.size(), quotient_size));
        const Coefficients reversed_numerator(polynomial.rbegin(), polynomial.rbegin() + quotient_size);
        auto quotient = convolve_mod(reversed_numerator,
                                     invert_formal_power_series(reversed_divisor, quotient_size));
        quotient.resize(quotient_size);
        std::reverse(quotient.begin(), quotient.end());
        auto product = convolve_mod(quotient, divisor);
        product.resize(degree);
        for (std::size_t i = 0; i < degree; ++i) {
            const auto value = polynomial[i];
            product[i] = value >= product[i] ? value - product[i] : value + modulus - product[i];
        }
        return product;
    }

    std::size_t build(std::size_t begin, std::size_t end) {
        const auto node = nodes_.size();
        nodes_.emplace_back();
        if (end - begin <= leaf_size) {
            auto& product = nodes_[node].product;
            product.reserve(end - begin + 1);
            product.push_back(1);
            for (auto i = begin; i < end; ++i) {
                const auto point = points_[i] % modulus;
                product.push_back(0);
                for (auto j = product.size(); --j > 0;) {
                    product[j] = subtract_product(product[j - 1], point, product[j]);
                }
                product[0] = subtract_product(0, point, product[0]);
            }
        } else {
            const auto middle = begin + (end - begin) / 2;
            const auto left = build(begin, middle);
            const auto right = build(middle, end);
            nodes_[node].right_child = right;
            nodes_[node].product = convolve_mod(nodes_[left].product, nodes_[right].product);
        }
        return node;
    }

    void evaluate_direct(const Coefficients& polynomial, std::size_t begin, std::size_t end) {
        for (auto i = begin; i < end; ++i) {
            const auto point = points_[i] % modulus;
            std::uint64_t value = 0;
            for (auto coefficient = polynomial.rbegin(); coefficient != polynomial.rend(); ++coefficient) {
                value = (value * point + *coefficient) % modulus;
            }
            values_[i] = static_cast<std::uint32_t>(value);
        }
    }

    void evaluate_node(std::size_t node, std::size_t begin, std::size_t end,
                       const Coefficients& polynomial) {
        const auto reduced = remainder(polynomial, nodes_[node].product);
        if (end - begin <= leaf_size) {
            evaluate_direct(reduced, begin, end);
        } else {
            const auto middle = begin + (end - begin) / 2;
            evaluate_node(node + 1, begin, middle, reduced);
            evaluate_node(nodes_[node].right_child, middle, end, reduced);
        }
    }

    const Coefficients& points_;
    Coefficients values_;
    std::vector<Node> nodes_;
};

}  // namespace detail

// Evaluate coefficients in ascending degree order at points, modulo 998244353.
inline std::vector<std::uint32_t> multipoint_evaluation(
    const std::vector<std::uint32_t>& coefficients, const std::vector<std::uint32_t>& points) {
    if (points.empty()) {
        return {};
    }
    if (points.size() > detail::ntt_max_length / 2 ||
        coefficients.size() > detail::ntt_max_length / 2) {
        throw std::length_error("multipoint evaluation exceeds 2^22 coefficients or points");
    }
    auto polynomial = coefficients;
    for (auto& value : polynomial) {
        value %= detail::MultipointEvaluation::modulus;
    }
    while (!polynomial.empty() && polynomial.back() == 0) {
        polynomial.pop_back();
    }
    return detail::MultipointEvaluation(points).evaluate(polynomial);
}

}  // namespace cp
#endif
