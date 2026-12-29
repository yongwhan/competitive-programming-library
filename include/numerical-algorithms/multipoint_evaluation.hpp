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

    Coefficients newton_coefficients(Coefficients polynomial) {
        build(0, points_.size());
        convert_node(0, 0, points_.size(), std::move(polynomial));
        return std::move(values_);
    }

    Coefficients interpolate(const Coefficients& values) {
        build(0, points_.size());
        const auto& product = nodes_.front().product;
        Coefficients derivative(points_.size());
        for (std::size_t i = 1; i < product.size(); ++i) {
            derivative[i - 1] = std::uint64_t{i} * product[i] % modulus;
        }
        evaluate_node(0, 0, points_.size(), derivative);
        for (std::size_t i = 0; i < values_.size(); ++i) {
            if (values_[i] == 0) {
                throw std::invalid_argument("interpolation points must be distinct modulo 998244353");
            }
            values_[i] = ntt_multiply<modulus>(values[i] % modulus,
                modular_power<modulus>(values_[i], modulus - 2));
        }
        return interpolate_node(0, 0, points_.size());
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

    static Coefficients remainder(const Coefficients& polynomial, const Coefficients& divisor,
                                  Coefficients* quotient_out = nullptr) {
        if (polynomial.size() < divisor.size()) {
            return polynomial;
        }
        const auto degree = divisor.size() - 1;
        const auto quotient_size = polynomial.size() - degree;
        if (degree <= leaf_size || quotient_size <= leaf_size) {
            auto result = polynomial;
            if (quotient_out) quotient_out->resize(quotient_size);
            for (std::size_t i = quotient_size; i-- > 0;) {
                const auto leading = result[i + degree];
                if (quotient_out) (*quotient_out)[i] = leading;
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
        if (quotient_out) *quotient_out = std::move(quotient);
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

    void convert_node(std::size_t node, std::size_t begin, std::size_t end,
                      Coefficients polynomial) {
        if (end - begin <= leaf_size) {
            for (auto i = begin; i < end; ++i) {
                const auto point = points_[i] % modulus;
                for (std::size_t j = polynomial.size() - 1; j > 0; --j) {
                    polynomial[j - 1] = (polynomial[j - 1] +
                        ntt_multiply<modulus>(point, polynomial[j])) % modulus;
                }
                values_[i] = polynomial.front();
                polynomial.erase(polynomial.begin());
            }
            return;
        }
        const auto middle = begin + (end - begin) / 2;
        Coefficients quotient;
        auto low = remainder(polynomial, nodes_[node + 1].product, &quotient);
        // The left product multiplies every Newton basis element in the right half.
        convert_node(node + 1, begin, middle, std::move(low));
        convert_node(nodes_[node].right_child, middle, end, std::move(quotient));
    }

    Coefficients interpolate_node(std::size_t node, std::size_t begin, std::size_t end) const {
        if (end - begin <= leaf_size) {
            const auto& product = nodes_[node].product;
            Coefficients result(end - begin);
            for (auto i = begin; i < end; ++i) {
                const auto point = points_[i] % modulus;
                // Synthetic division by (x - point), weighted by y / P'(point).
                std::uint32_t quotient = 1;
                for (auto j = result.size(); j-- > 0;) {
                    result[j] = (result[j] + ntt_multiply<modulus>(values_[i], quotient)) % modulus;
                    quotient = (product[j] + ntt_multiply<modulus>(point, quotient)) % modulus;
                }
            }
            return result;
        }
        const auto middle = begin + (end - begin) / 2;
        const auto right = nodes_[node].right_child;
        auto result = convolve_mod(interpolate_node(node + 1, begin, middle), nodes_[right].product);
        const auto other = convolve_mod(interpolate_node(right, middle, end), nodes_[node + 1].product);
        for (std::size_t i = 0; i < result.size(); ++i) {
            result[i] = (result[i] + other[i]) % modulus;
        }
        return result;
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

// Interpolate at distinct points modulo 998244353. Return exactly points.size()
// coefficients in ascending degree order, including any trailing zeros.
inline std::vector<std::uint32_t> polynomial_interpolation(
    const std::vector<std::uint32_t>& points, const std::vector<std::uint32_t>& values) {
    if (points.size() != values.size()) {
        throw std::invalid_argument("interpolation needs one value per point");
    }
    if (points.empty()) {
        return {};
    }
    if (points.size() > detail::ntt_max_length / 2) {
        throw std::length_error("polynomial interpolation exceeds 2^22 points");
    }
    return detail::MultipointEvaluation(points).interpolate(values);
}

// Convert to the basis 1, (x-p[0]), (x-p[0])(x-p[1]), ... over F_998244353.
inline std::vector<std::uint32_t> monomial_to_newton_basis(
    const std::vector<std::uint32_t>& coefficients, const std::vector<std::uint32_t>& points) {
    if (coefficients.size() != points.size()) {
        throw std::invalid_argument("Newton conversion needs one point per coefficient");
    }
    if (points.empty()) return {};
    if (points.size() > detail::ntt_max_length / 2) {
        throw std::length_error("Newton conversion exceeds 2^22 coefficients");
    }
    auto polynomial = coefficients;
    for (auto& value : polynomial) value %= detail::MultipointEvaluation::modulus;
    return detail::MultipointEvaluation(points).newton_coefficients(std::move(polynomial));
}

namespace detail {

constexpr std::uint32_t geometric_modulus = 998244353;

inline std::vector<std::uint32_t> geometric_chirp(std::uint32_t ratio, std::size_t count) {
    std::vector<std::uint32_t> result(count, 1);
    std::uint32_t power = 1;
    for (std::size_t i = 1; i < count; ++i) {
        result[i] = ntt_multiply<geometric_modulus>(result[i - 1], power);
        power = ntt_multiply<geometric_modulus>(power, ratio);
    }
    return result;
}

}  // namespace detail

// Evaluate f(first * ratio^i) over F_998244353 for i in [0, count).
inline std::vector<std::uint32_t> multipoint_evaluation_geometric(
    const std::vector<std::uint32_t>& coefficients, std::uint32_t first,
    std::uint32_t ratio, std::size_t count) {
    constexpr auto mod = detail::geometric_modulus;
    if (!count) return {};
    if (count > detail::ntt_max_length / 4 || coefficients.size() > detail::ntt_max_length / 4) {
        throw std::length_error("geometric evaluation exceeds 2^21 entries per input");
    }
    if (coefficients.empty()) return std::vector<std::uint32_t>(count);
    first %= mod;
    ratio %= mod;
    const auto n = coefficients.size();
    if (first == 0 || ratio == 0) {
        auto result = std::vector<std::uint32_t>(count, coefficients.front() % mod);
        if (first != 0) result.front() = multipoint_evaluation(coefficients, {first}).front();
        return result;
    }

    // ratio^(i*j) = chirp[i+j] / (chirp[i] * chirp[j]).
    const auto chirp = detail::geometric_chirp(ratio, n + count - 1);
    const auto inverse_chirp = detail::geometric_chirp(
        modular_power<mod>(ratio, mod - 2), std::max(n, count));
    std::vector<std::uint32_t> weighted(n);
    std::uint32_t power = 1;
    for (std::size_t i = 0; i < n; ++i) {
        weighted[n - 1 - i] = std::uint64_t{coefficients[i]} * power % mod *
            inverse_chirp[i] % mod;
        power = detail::ntt_multiply<mod>(power, first);
    }
    const auto product = convolve_mod(weighted, chirp);
    std::vector<std::uint32_t> result(count);
    for (std::size_t j = 0; j < count; ++j) {
        result[j] = detail::ntt_multiply<mod>(product[n - 1 + j], inverse_chirp[j]);
    }
    return result;
}

// Interpolate at first * ratio^i for i in [0, values.size()). Points must be distinct.
inline std::vector<std::uint32_t> polynomial_interpolation_geometric(
    const std::vector<std::uint32_t>& values, std::uint32_t first, std::uint32_t ratio) {
    constexpr auto mod = detail::geometric_modulus;
    const auto n = values.size();
    if (n > detail::ntt_max_length / 2) {
        throw std::length_error("geometric interpolation exceeds 2^22 points");
    }
    if (n == 0) return {};
    first %= mod;
    ratio %= mod;
    if (n == 1) return {values.front() % mod};
    if (n == 2) {
        return polynomial_interpolation({first, detail::ntt_multiply<mod>(first, ratio)}, values);
    }
    if (first == 0 || ratio == 0) throw std::invalid_argument("geometric points must be distinct");

    const auto chirp = detail::geometric_chirp(ratio, n);
    const auto inverse_chirp = detail::geometric_chirp(modular_power<mod>(ratio, mod - 2), n);
    std::vector<std::uint32_t> factor(n, 1), differences(n, 1), reciprocal(n);
    std::uint32_t ratio_power = ratio;
    for (std::size_t i = 1; i < n; ++i) {
        differences[i] = (mod + 1 - ratio_power) % mod;
        factor[i] = detail::ntt_multiply<mod>(factor[i - 1], differences[i]);
        ratio_power = detail::ntt_multiply<mod>(ratio_power, ratio);
    }
    if (factor.back() == 0) throw std::invalid_argument("geometric points must be distinct");
    reciprocal.back() = modular_power<mod>(factor.back(), mod - 2);
    for (std::size_t i = n - 1; i > 0; --i) {
        reciprocal[i - 1] = detail::ntt_multiply<mod>(reciprocal[i], differences[i]);
    }

    // Derive the Newton coefficients for the normalized points ratio^i.
    std::vector<std::uint32_t> samples(n), weights(n);
    for (std::size_t i = 0; i < n; ++i) {
        auto value = detail::ntt_multiply<mod>(values[i] % mod, reciprocal[i]);
        samples[i] = i % 2 != 0 && value != 0 ? mod - value : value;
        weights[i] = detail::ntt_multiply<mod>(chirp[i], reciprocal[i]);
    }
    const auto divided_differences = convolve_mod(samples, weights);
    // Expand the Newton basis by the finite q-binomial formula.
    for (std::size_t i = 0; i < n; ++i) {
        samples[n - 1 - i] = std::uint64_t{divided_differences[i]} * inverse_chirp[i] % mod *
            factor[i] % mod;
        if (i % 2 != 0 && weights[i] != 0) weights[i] = mod - weights[i];
    }
    const auto expanded = convolve_mod(samples, weights);
    // Convert the polynomial in x / first to the original scale.
    const auto inverse_first = modular_power<mod>(first, mod - 2);
    std::uint32_t power = 1;
    std::vector<std::uint32_t> result(n);
    for (std::size_t i = 0; i < n; ++i) {
        result[i] = std::uint64_t{expanded[n - 1 - i]} * reciprocal[i] % mod * power % mod;
        power = detail::ntt_multiply<mod>(power, inverse_first);
    }
    return result;
}

}  // namespace cp
#endif
