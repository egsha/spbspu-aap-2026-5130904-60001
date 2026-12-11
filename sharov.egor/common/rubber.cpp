#include "rubber.hpp"

#include <cmath>
#include <stdexcept>

#include "shape-utils.hpp"

namespace sharov {
  namespace {
    double getDistance(const point_t &first, const point_t &second)
    {
      const double dx = first.x - second.x;
      const double dy = first.y - second.y;
      return std::sqrt(dx * dx + dy * dy);
    }
  }

  Rubber::Rubber(double outer_radius, double inner_radius, const point_t &outer_center, const point_t &inner_center):
    outer_radius_(outer_radius),
    inner_radius_(inner_radius),
    outer_center_(outer_center),
    inner_center_(inner_center)
  {
    validatePositive(outer_radius_, "rubber outer radius must be positive");
    validatePositive(inner_radius_, "rubber inner radius must be positive");
    if (!(outer_radius_ > inner_radius_)) {
      throw std::invalid_argument("rubber outer radius must be greater than the inner radius");
    }
    const double distance = getDistance(outer_center_, inner_center_);
    if (!(distance > 0.0)) {
      throw std::invalid_argument("rubber circles must not be coaxial");
    }
    if (!(distance + inner_radius_ <= outer_radius_)) {
      throw std::invalid_argument("rubber inner circle must lie inside the outer one");
    }
  }

  double Rubber::getArea() const
  {
    return PI * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Rubber::getFrameRect() const
  {
    return rectangle_t{DIAMETER_FACTOR * outer_radius_, DIAMETER_FACTOR * outer_radius_, outer_center_};
  }

  void Rubber::move(const point_t &position)
  {
    move(position.x - inner_center_.x, position.y - inner_center_.y);
  }

  void Rubber::move(double dx, double dy)
  {
    outer_center_.x += dx;
    outer_center_.y += dy;
    inner_center_.x += dx;
    inner_center_.y += dy;
  }

  void Rubber::scale(double coefficient)
  {
    validatePositive(coefficient, "scale coefficient must be positive");
    outer_radius_ *= coefficient;
    inner_radius_ *= coefficient;
    outer_center_.x = inner_center_.x + (outer_center_.x - inner_center_.x) * coefficient;
    outer_center_.y = inner_center_.y + (outer_center_.y - inner_center_.y) * coefficient;
  }

  Shape *Rubber::clone() const
  {
    return new Rubber(*this);
  }
}
