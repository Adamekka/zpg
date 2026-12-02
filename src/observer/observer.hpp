#pragma once

namespace observer {

// For Shader
template<typename Event> class Observer {
  public:
    virtual ~Observer() = default;

    // The subject calls this after every change.
    virtual auto notify(const Event& event) const -> void = 0;
};

} // namespace observer
