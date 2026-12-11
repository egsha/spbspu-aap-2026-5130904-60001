#include "composite-shape.hpp"

#include <cstddef>
#include <stdexcept>

#include "../common/shape-utils.hpp"

namespace sharov {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0) {
      return;
    }
    Shape **const copies = new Shape *[other.size_];
    std::size_t created = 0;
    try {
      for (; created < other.size_; ++created) {
        copies[created] = other.shapes_[created]->clone();
      }
    } catch (...) {
      for (std::size_t i = 0; i < created; ++i) {
        delete copies[i];
      }
      delete[] copies;
      throw;
    }
    shapes_ = copies;
    size_ = other.size_;
    capacity_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other) {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other) {
      clear();
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void CompositeShape::preappend(Shape *shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(Shape *shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, Shape *shape)
  {
    if (index > size_) {
      throw std::out_of_range("composite shape index is out of range");
    }
    if (shape == nullptr) {
      throw std::invalid_argument("shape must not be null");
    }
    insertAt(index, shape);
  }

  Shape &CompositeShape::first()
  {
    if (size_ == 0) {
      throw std::out_of_range("composite shape is empty");
    }
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    if (size_ == 0) {
      throw std::out_of_range("composite shape is empty");
    }
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    if (size_ == 0) {
      throw std::out_of_range("composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0) {
      throw std::out_of_range("composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("composite shape index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("composite shape index is out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("composite shape index is out of range");
    }
    delete removeAt(index);
  }

  void CompositeShape::dropFirst()
  {
    if (size_ == 0) {
      throw std::out_of_range("composite shape is empty");
    }
    delete removeAt(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0) {
      throw std::out_of_range("composite shape is empty");
    }
    delete removeAt(size_ - 1);
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
      area += shapes_[i]->getArea();
    }
    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0) {
      throw std::logic_error("composite shape is empty");
    }
    const rectangle_t firstFrame = shapes_[0]->getFrameRect();
    double minimum_x = firstFrame.pos.x - firstFrame.width * HALF;
    double maximum_x = firstFrame.pos.x + firstFrame.width * HALF;
    double minimum_y = firstFrame.pos.y - firstFrame.height * HALF;
    double maximum_y = firstFrame.pos.y + firstFrame.height * HALF;
    for (std::size_t i = 1; i < size_; ++i) {
      const rectangle_t frameRect = shapes_[i]->getFrameRect();
      const double left = frameRect.pos.x - frameRect.width / 2.0;
      const double right = frameRect.pos.x + frameRect.width / 2.0;
      const double bottom = frameRect.pos.y - frameRect.height / 2.0;
      const double top = frameRect.pos.y + frameRect.height / 2.0;
      if (left < minimum_x) {
        minimum_x = left;
      }
      if (right > maximum_x) {
        maximum_x = right;
      }
      if (bottom < minimum_y) {
        minimum_y = bottom;
      }
      if (top > maximum_y) {
        maximum_y = top;
      }
    }
    const point_t center{(minimum_x + maximum_x) / 2.0, (minimum_y + maximum_y) / 2.0};
    return rectangle_t{maximum_x - minimum_x, maximum_y - minimum_y, center};
  }

  void CompositeShape::move(const point_t &position)
  {
    if (size_ == 0) {
      return;
    }
    const point_t center = getFrameRect().pos;
    move(position.x - center.x, position.y - center.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i) {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double coefficient)
  {
    validatePositive(coefficient, "scale coefficient must be positive");
    if (size_ == 0) {
      return;
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i) {
      const point_t shapeCenter = shapes_[i]->getFrameRect().pos;
      shapes_[i]->scale(coefficient);
      const point_t scaledCenter = shapes_[i]->getFrameRect().pos;
      const point_t targetCenter{
          center.x + (shapeCenter.x - center.x) * coefficient, center.y + (shapeCenter.y - center.y) * coefficient};
      shapes_[i]->move(targetCenter.x - scaledCenter.x, targetCenter.y - scaledCenter.y);
    }
  }

  Shape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
}
