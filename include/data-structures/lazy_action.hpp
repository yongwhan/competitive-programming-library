// SPDX-License-Identifier: MIT
#ifndef CP_LAZY_ACTION_HPP
#define CP_LAZY_ACTION_HPP

#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>

namespace cp {

// Map(action, fold, length) applies a uniform pointwise update.
// Compose(newer, older) applies older first.
template <class Tag, class Map, class Compose>
struct LazyAction {
    using Action = Tag;
    static constexpr bool enabled = true;

    Map map;
    Compose compose;
};

template <class Tag, class Map, class Compose>
auto make_lazy_action(Map map, Compose compose) {
    return LazyAction<Tag, Map, Compose>{std::move(map), std::move(compose)};
}

namespace detail {
struct PositionDependentAction {};
}  // namespace detail

// Shift(action, offset) rebases a tag at a later position.
// Reverse(action, length) describes the same update in reverse order.
template <class Tag, class Map, class Compose, class Shift, class Reverse>
struct PositionDependentLazyAction : detail::PositionDependentAction {
    using Action = Tag;
    static constexpr bool enabled = true;

    Map map;
    Compose compose;
    Shift shift;
    Reverse reverse;
};

template <class Tag, class Map, class Compose, class Shift, class Reverse>
auto make_position_dependent_lazy_action(Map map, Compose compose, Shift shift, Reverse reverse) {
    return PositionDependentLazyAction<Tag, Map, Compose, Shift, Reverse>{
        {}, std::move(map), std::move(compose), std::move(shift), std::move(reverse)};
}

namespace detail {

struct NoLazyAction {
    struct Action {};
    static constexpr bool enabled = false;
};

template <class Update>
struct LazyActionSlot {
    using Action = typename Update::Action;
    static constexpr bool position_dependent = std::is_base_of_v<PositionDependentAction, Update>;
    std::optional<Action> pending;

    template <class Value>
    void apply(Update& update, const Action& action, std::size_t length, std::size_t left_length,
               Value& value, Value& forward, Value& backward) {
        forward = update.map(action, forward, length);
        if constexpr (position_dependent) {
            value = update.map(update.shift(action, left_length), value, 1);
            backward = update.map(update.reverse(action, length), backward, length);
        } else {
            value = update.map(action, value, 1);
            backward = update.map(action, backward, length);
        }
        if (length > 1) {
            if (pending) {
                pending = update.compose(action, *pending);
            } else {
                pending = action;
            }
        }
    }

    void reverse_pending(Update& update, std::size_t length) {
        if constexpr (position_dependent) {
            if (pending) {
                pending = update.reverse(*pending, length);
            }
        }
    }

    template <class Apply>
    void push_pending(Update& update, std::size_t left, std::size_t right, std::size_t left_length,
                      Apply apply_to) {
        if (!pending) {
            return;
        }
        apply_to(left, *pending);
        if (right != 0) {
            if constexpr (position_dependent) {
                apply_to(right, update.shift(*pending, left_length + 1));
            } else {
                apply_to(right, *pending);
            }
        }
        pending.reset();
    }
};

template <>
struct LazyActionSlot<NoLazyAction> {};

}  // namespace detail
}  // namespace cp
#endif
