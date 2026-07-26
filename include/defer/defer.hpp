#pragma once

#include <utility>

namespace dts {

template <typename T>
class defer {
public:
  explicit defer(T&& lambda_) : lambda(std::forward<T>(lambda_)), active(true) {}
  defer(defer&& other) : lambda(std::move(other.lambda)), active(other.active) {
    other.active = false;
  }
  defer(const defer&) = delete;
  defer& operator=(const defer&) = delete;
  defer& operator=(defer&&) = delete;
  ~defer() { if (active) lambda(); }
private:
  T lambda;
  bool active;
};

template <typename T>
defer<T> make_defer(T&& lambda) {
  return defer<T>(std::forward<T>(lambda));
}

} // namespace dts
