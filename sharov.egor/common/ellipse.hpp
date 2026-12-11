#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace sharov {
  class Ellipse: public Shape {
  public:
    Ellipse(double horizontal_radius, double vertical_radius, const point_t &center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &position) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape *clone() const override;

  private:
    double horizontal_radius_;
    double vertical_radius_;
    point_t center_;
  };
}

#endif
