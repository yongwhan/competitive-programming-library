// SPDX-License-Identifier: MIT
#ifndef CP_PERMUTATION_COUNTING_HPP
#define CP_PERMUTATION_COUNTING_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

#include "mathematics/modular_combinatorics.hpp"

namespace cp {

template<std::uint32_t Mod>
std::uint32_t permutations_with_inversions(std::size_t n, std::size_t inversions) {
    using namespace counting_detail;
    const auto maximum = n == 0 ? 0 : n * (n - 1) / 2;
    if (inversions > maximum) return 0;
    inversions = std::min(inversions, maximum - inversions);
    std::vector<std::uint32_t> row(inversions + 1), next(inversions + 1);
    row[0] = 1 % Mod;
    for (std::size_t length = 2; length <= n; ++length) {
        std::uint32_t window = 0;
        const auto end = std::min(inversions, length * (length - 1) / 2);
        for (std::size_t i = 0; i <= end; ++i) {
            window = add<Mod>(window, row[i]);
            if (i >= length) window = subtract<Mod>(window, row[i - length]);
            next[i] = window;
        }
        row.swap(next);
    }
    return row[inversions];
}

// Entry k counts permutations with exactly k descents (equivalently, excedances).
template<std::uint32_t Mod>
std::vector<std::uint32_t> eulerian_distribution(std::size_t n) {
    using namespace counting_detail;
    std::vector<std::uint32_t> row(std::max<std::size_t>(1, n));
    row[0] = 1 % Mod;
    for (std::size_t length = 2; length <= n; ++length) {
        for (auto k = length; k-- > 1;) {
            row[k] = add<Mod>(multiply<Mod>(k + 1, row[k]), multiply<Mod>(length - k, row[k - 1]));
        }
    }
    return row;
}

// Count games with wins and losses for the first player, including turn order.
template<std::uint32_t Mod>
class ComparisonGameCounts {
public:
    explicit ComparisonGameCounts(std::size_t limit) : factorials_(Mod, limit), excedances_(limit + 1) {
        using namespace counting_detail;
        excedances_[0] = {1};
        for (std::size_t n = 1; n <= limit; ++n) {
            auto& row = excedances_[n];
            const auto& prev = excedances_[n - 1];
            row.resize(n);
            for (std::size_t k = 0; k < n; ++k) {
                if (k < prev.size()) row[k] = multiply<Mod>(k + 1, prev[k]);
                if (k > 0) row[k] = add<Mod>(row[k], multiply<Mod>(n - k, prev[k - 1]));
            }
        }
    }

    std::uint32_t count(std::size_t n, std::size_t wins, std::size_t losses) const {
        using namespace counting_detail;
        if (wins > n || losses > n - wins) return 0;
        const auto moved = wins + losses;
        if (moved == 0) return factorials_.factorial(n);
        if (wins == 0 || losses == 0) return 0;
        const auto score = std::min(wins, losses);  // Inversion interchanges the two scores.
        std::uint32_t arrangements = 0;
        for (std::size_t remaining = score + 1; remaining <= moved; ++remaining) {
            const auto signed_term = multiply<Mod>(choose<Mod>(factorials_, moved, remaining),
                                                   excedances_[remaining][score]);
            add_signed<Mod>(arrangements, signed_term, moved - remaining);
        }
        return multiply<Mod>(factorials_.factorial(n),
            multiply<Mod>(choose<Mod>(factorials_, n, moved), arrangements));
    }

private:
    PrimeBinomial factorials_;
    std::vector<std::vector<std::uint32_t>> excedances_;
};

// Permutations of 1..n without adjacent values differing by one. Mod is prime, n < Mod.
template<std::uint32_t Mod>
std::uint32_t permutations_without_consecutive_neighbors(std::size_t n) {
    using namespace counting_detail;
    const PrimeBinomial table(Mod, n);
    std::vector<std::uint32_t> powers(n + 1, 1);
    for (std::size_t i = 1; i <= n; ++i) powers[i] = add<Mod>(powers[i - 1], powers[i - 1]);
    auto answer = table.factorial(n);
    for (std::size_t bonds = 1; bonds < n; ++bonds) {
        std::uint32_t arrangements = 0;
        for (std::size_t runs = 1; runs <= std::min(bonds, n - bonds); ++runs) {
            const auto term = multiply<Mod>(powers[runs], multiply<Mod>(
                choose<Mod>(table, bonds - 1, runs - 1), choose<Mod>(table, n - bonds, runs)));
            arrangements = add<Mod>(arrangements, term);
        }
        add_signed<Mod>(answer, multiply<Mod>(arrangements, table.factorial(n - bonds)), bonds);
    }
    return answer;
}

// Count distinct permutations of a lowercase string without equal neighbors.
template<std::uint32_t Mod>
std::uint32_t reorders_without_equal_neighbors(std::string_view text) {
    using namespace counting_detail;
    std::array<std::size_t, 26> count{};
    for (char ch : text) ++count[ch - 'a'];
    const auto n = text.size();
    if (*std::max_element(count.begin(), count.end()) > (n + 1) / 2) return 0;
    const PrimeBinomial table(Mod, n);
    std::vector<std::uint32_t> coefficients{1};
    for (auto frequency : count) {
        if (frequency == 0) continue;
        std::vector<std::uint32_t> next(coefficients.size() + frequency);
        for (std::size_t blocks = 1; blocks <= frequency; ++blocks) {
            auto term = multiply<Mod>(choose<Mod>(table, frequency - 1, blocks - 1),
                                      table.inverse_factorial(blocks));
            if ((frequency - blocks) % 2 != 0) term = subtract<Mod>(0, term);
            for (std::size_t i = 0; i < coefficients.size(); ++i) {
                next[i + blocks] = add<Mod>(next[i + blocks], multiply<Mod>(term, coefficients[i]));
            }
        }
        coefficients.swap(next);
    }
    std::uint32_t total = 0;
    for (std::size_t blocks = 0; blocks <= n; ++blocks) {
        total = add<Mod>(total, multiply<Mod>(coefficients[blocks], table.factorial(blocks)));
    }
    return total;
}

}  // namespace cp
#endif
