// SPDX-License-Identifier: MIT
#ifndef CP_PREFIX_FOLD_HPP
#define CP_PREFIX_FOLD_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

// remove_prefix(prefix, whole) recovers the suffix after the prefix.
template <class Value, class Combine, class RemovePrefix>
class PrefixFold {
public:
    PrefixFold(const std::vector<Value>& values, Value identity, Combine combine,
               RemovePrefix remove_prefix)
        : remove_prefix_(std::move(remove_prefix)) {
        prefixes_.reserve(values.size() + 1);
        prefixes_.push_back(std::move(identity));
        for (const auto& value : values) {
            prefixes_.push_back(combine(prefixes_.back(), value));
        }
    }

    Value fold(std::size_t begin, std::size_t end) const {
        assert(begin <= end && end < prefixes_.size());
        return remove_prefix_(prefixes_[begin], prefixes_[end]);
    }

private:
    std::vector<Value> prefixes_;
    RemovePrefix remove_prefix_;
};

}  // namespace cp

#endif
