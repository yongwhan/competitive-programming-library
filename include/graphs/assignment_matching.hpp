// SPDX-License-Identifier: MIT
#ifndef CP_ASSIGNMENT_MATCHING_HPP
#define CP_ASSIGNMENT_MATCHING_HPP
#include <cstddef>
#include <utility>
#include <vector>
#include "graphs/hungarian_assignment.hpp"

namespace cp {

template<class Cost>
std::pair<Cost,std::vector<std::size_t>> assignment_matching(
    const std::vector<std::vector<Cost>>& costs) {
    auto result = hungarian_assignment(costs);
    return {result.cost,std::move(result.column_for_row)};
}

} // namespace cp
#endif
