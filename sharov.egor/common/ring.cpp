#include "ring.hpp"

#include "shape-utils.hpp"

namespace sharov {
  Ring::Ring(double outer_radius, double inner_radius, const point_t &center):
    outer_radius_(outer_radius),
    inner_radius_(inner_radius),
    center_(center)
  {
    validatePositive(outer_radius_, "ring outer radius must be positive");
    validatePositive(inner_radius_, "ring inner radius must be positive");
    if (!(outer_radius_ > inner_radius_)) {
      throw std::invalid_argument("ring outer radius must be greater than the inner radius");
    }
  }

  double Ring::getArea() const
  {
    return PI * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    return rectangle_t{DIAMETER_FACTOR * outer_radius_, DIAMETER_FACTOR * outer_radius_, center_};
  }

  void Ring::move(const point_t &position)
  {
    center_ = position;
  }

  void Ring::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ring::scale(double coefficient)
  {
    validatePositive(coefficient, "scale coefficient must be positive");
    outer_radius_ *= coefficient;
    inner_radius_ *= coefficient;
  }

  Shape *Ring::clone() const
  {
    return new Ring(*this);
  }
}
