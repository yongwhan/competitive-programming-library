// SPDX-License-Identifier: MIT
#ifndef CP_SUFFIX_INDEX_HPP
#define CP_SUFFIX_INDEX_HPP
#include <algorithm>
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

#include "strings/suffix_array.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using std::max;
using std::pair;
using std::size_t;
using std::string_view;
using std::vector;

inline pair<Indices, Indices> suffix_index(string_view text) {
    auto order = suffix_array(text);
    auto prefixes = longest_common_prefixes(text, order);
    return {std::move(order), std::move(prefixes)};
}
} // namespace cp
#endif
