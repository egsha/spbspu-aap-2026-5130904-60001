#include "ellipse.hpp"

#include "shape-utils.hpp"

namespace sharov {
  Ellipse::Ellipse(double horizontal_radius, double vertical_radius, const point_t &center):
    horizontal_radius_(horizontal_radius),
    vertical_radius_(vertical_radius),
    center_(center)
  {
    validatePositive(horizontal_radius_, "ellipse horizontal radius must be positive");
    validatePositive(vertical_radius_, "ellipse vertical radius must be positive");
  }

  double Ellipse::getArea() const
  {
    return PI * horizontal_radius_ * vertical_radius_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return rectangle_t{DIAMETER_FACTOR * horizontal_radius_, DIAMETER_FACTOR * vertical_radius_, center_};
  }

  void Ellipse::move(const point_t &position)
  {
    center_ = position;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double coefficient)
  {
    validatePositive(coefficient, "scale coefficient must be positive");
    horizontal_radius_ *= coefficient;
    vertical_radius_ *= coefficient;
  }

  Shape *Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
