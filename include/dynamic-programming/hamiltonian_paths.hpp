// SPDX-License-Identifier: MIT
#ifndef CP_HAMILTONIAN_PATHS_HPP
#define CP_HAMILTONIAN_PATHS_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace cp {

// Count directed paths with fixed endpoints that visit every vertex exactly once.
inline std::uint32_t count_hamiltonian_paths(
    std::size_t vertices, const std::vector<std::pair<std::size_t, std::size_t>>& edges,
    std::size_t start, std::size_t finish, std::uint32_t modulus) {
    assert(start < vertices && finish < vertices && modulus > 0);
    if (start == finish) {
        return vertices == 1 ? 1 % modulus : 0;
    }
    const auto middle = vertices - 2;
    assert(middle < std::numeric_limits<std::size_t>::digits);
    const auto states = std::size_t{1} << middle;
    assert(middle <= std::numeric_limits<std::size_t>::max() / states);

    std::vector<std::size_t> index(vertices);
    std::size_t next = 0;
    for (std::size_t v = 0; v < vertices; ++v) {
        if (v != start && v != finish) {
            index[v] = next++;
        }
    }
    const auto add = [modulus](std::uint32_t a, std::uint32_t b) {
        const auto sum = std::uint64_t{a} + b;
        return static_cast<std::uint32_t>(sum >= modulus ? sum - modulus : sum);
    };
    const auto one = 1 % modulus;
    std::vector<std::uint32_t> starts(middle), ends(middle);
    std::vector<std::vector<std::size_t>> incoming(middle);
    std::uint32_t direct = 0;
    for (const auto& [u, v] : edges) {
        assert(u < vertices && v < vertices);
        if (u == v || u == finish || v == start) {
            continue;
        }
        if (u == start && v == finish) {
            direct = add(direct, one);
        } else if (u == start) {
            starts[index[v]] = add(starts[index[v]], one);
        } else if (v == finish) {
            ends[index[u]] = add(ends[index[u]], one);
        } else {
            incoming[index[v]].push_back(index[u]);
        }
    }
    if (middle == 0) {
        return direct;
    }

    std::vector<std::uint32_t> ways(states * middle);
    for (std::size_t mask = 1; mask < states; ++mask) {
        for (std::size_t v = 0; v < middle; ++v) {
            const auto bit = std::size_t{1} << v;
            if ((mask & bit) == 0) {
                continue;
            }
            const auto previous = mask ^ bit;
            auto count = previous == 0 ? starts[v] : 0;
            for (const auto u : incoming[v]) {
                count = add(count, ways[previous * middle + u]);
            }
            ways[mask * middle + v] = count;
        }
    }

    std::uint32_t result = 0;
    for (std::size_t u = 0; u < middle; ++u) {
        const auto count = (std::uint64_t{ways[(states - 1) * middle + u]} * ends[u]) % modulus;
        result = add(result, static_cast<std::uint32_t>(count));
    }
    return result;
}

}  // namespace cp
#endif
