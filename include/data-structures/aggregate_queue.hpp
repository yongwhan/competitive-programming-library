// SPDX-License-Identifier: MIT

#ifndef CP_AGGREGATE_QUEUE_HPP
#define CP_AGGREGATE_QUEUE_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

// Combine must be associative. The supplied identity is returned for an empty queue.
template <class Value, class Combine>
class AggregateQueue {
public:
    AggregateQueue(Value identity, Combine combine)
        : identity_(std::move(identity)), combine_(std::move(combine)) {}

    bool empty() const { return front_.empty() && back_.empty(); }
    std::size_t size() const { return front_.size() + back_.size(); }

    void push(Value value) {
        Value aggregate = back_.empty() ? value : combine_(back_.back().aggregate, value);
        back_.push_back({std::move(value), std::move(aggregate)});
    }

    void pop() {
        assert(!empty());
        if (front_.empty()) {
            front_.reserve(back_.size());
            try {
                for (auto entry = back_.rbegin(); entry != back_.rend(); ++entry) {
                    const auto& value = entry->value;
                    Value aggregate = front_.empty() ? value : combine_(value, front_.back());
                    front_.push_back(std::move(aggregate));
                }
            } catch (...) {
                front_.clear();
                throw;
            }
            back_.clear();
        }
        front_.pop_back();
    }

    Value fold() const {
        if (front_.empty()) {
            return back_.empty() ? identity_ : back_.back().aggregate;
        }
        if (back_.empty()) {
            return front_.back();
        }
        return combine_(front_.back(), back_.back().aggregate);
    }

private:
    struct Entry {
        Value value;
        Value aggregate;
    };

    Value identity_;
    Combine combine_;
    std::vector<Value> front_;
    std::vector<Entry> back_;
};

}  // namespace cp

#endif
