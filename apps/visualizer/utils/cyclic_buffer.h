#pragma once

#include <array>
#include <cassert>
#include <cstddef>

namespace visualizer {

template <typename T, std::size_t Capacity>
class CyclicBuffer
{
  static_assert(Capacity > 0);

public:
  void push(const T &value)
  {
    data_[head_] = value;
    head_ = (head_ + 1) % Capacity;

    if (size_ < Capacity) ++size_;
  }

  void clear() noexcept
  {
    head_ = 0;
    size_ = 0;
  }

  [[nodiscard]] std::size_t size() const noexcept { return size_; }

  [[nodiscard]] bool empty() const noexcept { return size_ == 0; }

  [[nodiscard]] const T &operator[](std::size_t index) const
  {
    assert(index < size_);

    const auto oldest = (head_ + Capacity - size_) % Capacity;

    return data_[(oldest + index) % Capacity];
  }

private:
  std::array<T, Capacity> data_{};
  std::size_t head_ = 0;
  std::size_t size_ = 0;
};

} // namespace visualizer
