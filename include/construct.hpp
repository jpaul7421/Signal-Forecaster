#pragma once
// C++17 stand-in for std::construct_at (which is C++20): placement-new one object.
#include <new>
#include <utility>

namespace sf {

template <typename T, typename... Args>
T* construct_object(T* where, Args&&... args) {
  return ::new (static_cast<void*>(where)) T(std::forward<Args>(args)...);
}

}  // namespace sf
