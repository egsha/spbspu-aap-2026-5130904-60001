#include "composite-shape.hpp"

#include <cstddef>

namespace sharov {
  std::size_t CompositeShape::capacity() const
  {
    return capacity_;
  }

  void CompositeShape::reserve(std::size_t capacity)
  {
    if (capacity <= capacity_) {
      return;
    }
    Shape **const shapes = new Shape *[capacity];
    for (std::size_t i = 0; i < size_; ++i) {
      shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = shapes;
    capacity_ = capacity;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_) {
      return;
    }
    if (size_ == 0) {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape **const shapes = new Shape *[size_];
    for (std::size_t i = 0; i < size_; ++i) {
      shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = shapes;
    capacity_ = size_;
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    Shape **const shapes = shapes_;
    shapes_ = other.shapes_;
    other.shapes_ = shapes;

    const std::size_t storedSize = size_;
    size_ = other.size_;
    other.size_ = storedSize;

    const std::size_t storedCapacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = storedCapacity;
  }

  void CompositeShape::ensureCapacity(std::size_t required)
  {
    if (required <= capacity_) {
      return;
    }
    std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    if (new_capacity < required) {
      new_capacity = required;
    }
    reserve(new_capacity);
  }

  void CompositeShape::insertAt(std::size_t index, Shape *shape)
  {
    ensureCapacity(size_ + 1);
    for (std::size_t i = size_; i > index; --i) {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape;
    ++size_;
  }

  Shape *CompositeShape::removeAt(std::size_t index)
  {
    Shape *const removed = shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i) {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
    shapes_[size_] = nullptr;
    return removed;
  }
}
