#include "diamond.hpp"

#include "shape-utils.hpp"

namespace sharov {
  Diamond::Diamond(double horizontal_diagonal, double vertical_diagonal, const point_t &center):
    horizontal_diagonal_(horizontal_diagonal),
    vertical_diagonal_(vertical_diagonal),
    center_(center)
  {
    validatePositive(horizontal_diagonal_, "diamond horizontal diagonal must be positive");
    validatePositive(vertical_diagonal_, "diamond vertical diagonal must be positive");
  }

  double Diamond::getArea() const
  {
    return horizontal_diagonal_ * vertical_diagonal_ * HALF;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return rectangle_t{horizontal_diagonal_, vertical_diagonal_, center_};
  }

  void Diamond::move(const point_t &position)
  {
    center_ = position;
  }

  void Diamond::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double coefficient)
  {
    validatePositive(coefficient, "scale coefficient must be positive");
    horizontal_diagonal_ *= coefficient;
    vertical_diagonal_ *= coefficient;
  }

  Shape *Diamond::clone() const
  {
    return new Diamond(*this);
  }
}
