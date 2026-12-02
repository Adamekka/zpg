#pragma once

#include "observer.hpp"
#include <vector>

namespace observer {

// For Camera
template<typename Event> class Subject {
  public:
    auto attach(const Observer<Event>& observer) -> void {
        this->observers.emplace_back(&observer);
    }

    auto detach(const Observer<Event>& observer) -> void {
        std::erase(this->observers, &observer);
    }

    auto notify_all(const Event& event) const -> void {
        for (const auto* const observer : this->observers) {
            observer->notify(event);
        }
    }

  private:
    std::vector<const Observer<Event>*> observers;
};

} // namespace observer
