// SPDX-License-Identifier: MIT
#ifndef CP_COMBINATORIAL_DISTRIBUTIONS_HPP
#define CP_COMBINATORIAL_DISTRIBUTIONS_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

#include "mathematics/modular_power.hpp"
#include "mathematics/prime_binomial.hpp"

namespace cp {

// Sequences of length n using every one of symbols distinguished symbols.
template<std::uint32_t Mod>
std::uint32_t surjective_sequence_count(std::size_t n, std::size_t symbols) {
    using namespace counting_detail;
    if (symbols > n) return 0;
    const PrimeBinomial table(Mod, symbols);
    std::uint32_t total = 0;
    for (std::size_t i = 0; i <= symbols; ++i) {
        add_signed<Mod>(total, multiply<Mod>(choose<Mod>(table, symbols, i), modular_power<Mod>(i, n)),
            symbols - i);
    }
    return total;
}

// Counts of labeled tournaments on n vertices by number of strong components.
template<std::uint32_t Mod>
std::vector<std::uint32_t> tournament_component_distribution(std::size_t n) {
    using namespace counting_detail;
    const PrimeBinomial table(Mod, n);
    std::vector<std::uint32_t> total(n + 1, 1), strong(n + 1), result(n + 1);
    std::vector<std::vector<std::uint32_t>> first_choices(n + 1);
    for (std::size_t size = 1; size <= n; ++size) {
        total[size] = modular_power<Mod>(2, size * (size - 1) / 2);
        auto connected = total[size];
        auto& first = first_choices[size];
        first.resize(size + 1);
        for (std::size_t c = 1; c < size; ++c) {
            first[c] = multiply<Mod>(choose<Mod>(table, size, c), strong[c]);
            connected = subtract<Mod>(connected, multiply<Mod>(first[c], total[size - c]));
        }
        first[size] = strong[size] = connected;
    }
    std::vector<std::uint32_t> previous(n + 1), current(n + 1);
    previous[0] = 1;
    if (n == 0) result[0] = 1;
    for (std::size_t components = 1; components <= n; ++components) {
        current[components - 1] = 0;
        for (std::size_t vertices = components; vertices <= n; ++vertices) {
            std::uint32_t count = 0;
            for (std::size_t size = 1; size <= vertices - components + 1; ++size) {
                count = add<Mod>(count, multiply<Mod>(first_choices[vertices][size], previous[vertices - size]));
            }
            current[vertices] = count;
        }
        result[components] = current[n];
        previous.swap(current);
    }
    return result;
}

// Counts of labeled functions on n vertices by number of weak components.
template<std::uint32_t Mod>
std::vector<std::uint32_t> functional_component_distribution(std::size_t n) {
    using namespace counting_detail;
    const PrimeBinomial table(Mod, n);
    std::vector<std::uint32_t> powers(n + 1, 1), cycles(n + 1), result(n + 1);
    for (std::size_t i = 1; i <= n; ++i) powers[i] = multiply<Mod>(powers[i - 1], n);
    cycles[0] = 1;
    if (n == 0) result[0] = 1;
    for (std::size_t cyclic = 1; cyclic <= n; ++cyclic) {
        const auto rooted_forests = cyclic == n ? 1 : multiply<Mod>(cyclic, powers[n - cyclic - 1]);
        const auto weight = multiply<Mod>(choose<Mod>(table, n, cyclic), rooted_forests);
        for (auto components = cyclic; components > 0; --components) {
            cycles[components] = add<Mod>(cycles[components - 1],
                multiply<Mod>(cyclic - 1, cycles[components]));
            result[components] = add<Mod>(result[components], multiply<Mod>(weight, cycles[components]));
        }
        cycles[0] = 0;
    }
    return result;
}

}  // namespace cp
#endif
