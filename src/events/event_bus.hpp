#pragma once

#include "events/game_event.hpp"

#include <vector>

namespace monopoly {
    class EventObserver {
    public:
        virtual ~EventObserver() = default;

        virtual void on_event(const GameEvent &event) = 0;
    };

    class EventBus {
    public:
        void subscribe(EventObserver &observer);

        void unsubscribe(EventObserver &observer) noexcept;

        void publish(const GameEvent &event) const;

    private:
        std::vector<EventObserver *> observers_;
    };
} // namespace monopoly
