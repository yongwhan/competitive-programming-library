// SPDX-License-Identifier: MIT
#ifndef CP_AGGREGATE_DEQUE_HPP
#define CP_AGGREGATE_DEQUE_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {

// Fold in front-to-back order. Combine is associative with the supplied identity.
template <class Value, class Combine>
class AggregateDeque {
public:
    AggregateDeque(Value identity, Combine combine)
        : identity_(std::move(identity)), combine_(std::move(combine)) {}

    bool empty() const { return front_.empty() && back_.empty(); }
    std::size_t size() const { return front_.size() + back_.size(); }

    void push_front(Value value) { append(front_, std::move(value), true); }
    void push_back(Value value) { append(back_, std::move(value), false); }

    void pop_front() {
        assert(!empty());
        if (front_.empty()) {
            rebalance(back_, front_, true);
        }
        front_.pop_back();
    }

    void pop_back() {
        assert(!empty());
        if (back_.empty()) {
            rebalance(front_, back_, false);
        }
        back_.pop_back();
    }

    Value fold() const {
        if (front_.empty()) {
            return back_.empty() ? identity_ : back_.back().aggregate;
        }
        if (back_.empty()) {
            return front_.back().aggregate;
        }
        return combine_(front_.back().aggregate, back_.back().aggregate);
    }

private:
    struct Entry {
        Value value;
        Value aggregate;
    };
    using Stack = std::vector<Entry>;

    void append(Stack& stack, Value value, bool reversed) {
        Value aggregate = value;
        if (!stack.empty()) {
            const auto& previous = stack.back().aggregate;
            aggregate = reversed ? combine_(value, previous) : combine_(previous, value);
        }
        stack.push_back({std::move(value), std::move(aggregate)});
    }

    void rebalance(Stack& source, Stack& destination, bool destination_reversed) {
        const auto moved = source.size() - source.size() / 2;
        Stack new_destination, new_source;
        new_destination.reserve(moved);
        new_source.reserve(source.size() - moved);
        for (std::size_t i = moved; i > 0; --i) {
            append(new_destination, source[i - 1].value, destination_reversed);
        }
        for (std::size_t i = moved; i < source.size(); ++i) {
            append(new_source, source[i].value, !destination_reversed);
        }
        destination.swap(new_destination);
        source.swap(new_source);
    }

    Value identity_;
    Combine combine_;
    Stack front_, back_;
};

}  // namespace cp
#endif
