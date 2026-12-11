#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace sharov {
  class Rubber: public Shape {
  public:
    Rubber(double outer_radius, double inner_radius, const point_t &outer_center, const point_t &inner_center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &position) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape *clone() const override;

  private:
    double outer_radius_;
    double inner_radius_;
    point_t outer_center_;
    point_t inner_center_;
  };
}

#endif
