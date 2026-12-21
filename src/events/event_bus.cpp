#include "events/event_bus.hpp"

#include <algorithm>

namespace monopoly {
    void EventBus::subscribe(EventObserver &observer) {
        if (std::find(observers_.begin(), observers_.end(), &observer) == observers_.end()) {
            observers_.push_back(&observer);
        }
    }

    void EventBus::unsubscribe(EventObserver &observer) noexcept {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), &observer), observers_.end());
    }

    void EventBus::publish(const GameEvent &event) const {
        for (auto *observer: observers_) {
            observer->on_event(event);
        }
    }
} // namespace monopoly
