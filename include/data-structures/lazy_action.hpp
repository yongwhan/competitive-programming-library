// SPDX-License-Identifier: MIT
#ifndef CP_LAZY_ACTION_HPP
#define CP_LAZY_ACTION_HPP

#include <cstddef>
#include <optional>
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

struct NoLazyAction {
    struct Action {};
    static constexpr bool enabled = false;
};

template <class Update>
struct LazyActionSlot {
    using Action = typename Update::Action;
    std::optional<Action> pending;

    template <class Value>
    void apply(Update& update, const Action& action, std::size_t length,
               Value& value, Value& forward, Value& backward) {
        value = update.map(action, value, 1);
        forward = update.map(action, forward, length);
        backward = update.map(action, backward, length);
        if (length > 1) {
            if (pending) {
                pending = update.compose(action, *pending);
            } else {
                pending = action;
            }
        }
    }
};

template <>
struct LazyActionSlot<NoLazyAction> {};

}  // namespace detail
}  // namespace cp
#endif
