#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>

#include "../common/circle.hpp"
#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "../common/triangle.hpp"

#include "composite-shape.hpp"

namespace sharov {
  namespace {
    constexpr double RECTANGLE_WIDTH = 6.0;
    constexpr double RECTANGLE_HEIGHT = 4.0;
    constexpr double SQUARE_SIDE = 3.0;
    constexpr double DIAMOND_HORIZONTAL = 5.0;
    constexpr double DIAMOND_VERTICAL = 3.0;
    constexpr double CIRCLE_RADIUS = 2.0;
    constexpr double RING_OUTER_RADIUS = 3.0;
    constexpr double RING_INNER_RADIUS = 1.5;
    constexpr double ELLIPSE_HORIZONTAL = 4.0;
    constexpr double ELLIPSE_VERTICAL = 2.0;
    constexpr double TRIANGLE_LEG_X = 4.0;
    constexpr double TRIANGLE_LEG_Y = 3.0;

    constexpr point_t RECTANGLE_CENTER{-RECTANGLE_WIDTH, 1.0};
    constexpr point_t SQUARE_CENTER{-1.0, TRIANGLE_LEG_X};
    constexpr point_t DIAMOND_CENTER{TRIANGLE_LEG_X, DIAMOND_HORIZONTAL};
    constexpr point_t CIRCLE_CENTER{1.0, -CIRCLE_RADIUS};
    constexpr point_t RING_CENTER{-SQUARE_SIDE, -TRIANGLE_LEG_X};
    constexpr point_t ELLIPSE_CENTER{RECTANGLE_WIDTH, -SQUARE_SIDE};
    constexpr point_t TRIANGLE_FIRST{0.0, 0.0};
    constexpr point_t TRIANGLE_SECOND{TRIANGLE_LEG_X, 0.0};
    constexpr point_t TRIANGLE_THIRD{0.0, TRIANGLE_LEG_Y};

    void printFrameRect(const rectangle_t &frame_rect)
    {
      std::cout << "pos = (" << frame_rect.pos.x << ", " << frame_rect.pos.y << "), width = " << frame_rect.width
                << ", height = " << frame_rect.height;
    }

    void printReport(const char *const title, const CompositeShape &composite, const char *const *const names)
    {
      std::cout << title << "\n";
      for (std::size_t i = 0; i < composite.size(); ++i) {
        const Shape &shape = composite.at(i);
        std::cout << "  " << names[i] << ": area = " << shape.getArea() << ", frame rect: ";
        printFrameRect(shape.getFrameRect());
        std::cout << "\n";
      }
      std::cout << "  total area = " << composite.getArea() << "\n";
      std::cout << "  common frame rect: ";
      printFrameRect(composite.getFrameRect());
      std::cout << "\n";
    }

    void scaleShape(Shape &shape, const point_t &point, double coefficient)
    {
      const point_t center = shape.getFrameRect().pos;
      shape.move(point_t{point.x - center.x, point.y - center.y});
      shape.scale(coefficient);
      const point_t scaledCenter = shape.getFrameRect().pos;
      const point_t targetCenter{
          point.x + (center.x - point.x) * coefficient, point.y + (center.y - point.y) * coefficient};
      shape.move(targetCenter.x - scaledCenter.x, targetCenter.y - scaledCenter.y);
    }

    void appendOwned(CompositeShape &composite, Shape *const shape)
    {
      try {
        composite.append(shape);
      } catch (...) {
        delete shape;
        throw;
      }
    }

    int runDemo()
    {
      CompositeShape composite;
      appendOwned(composite, new Rectangle(RECTANGLE_WIDTH, RECTANGLE_HEIGHT, RECTANGLE_CENTER));
      appendOwned(composite, new Square(SQUARE_SIDE, SQUARE_CENTER));
      appendOwned(composite, new Diamond(DIAMOND_HORIZONTAL, DIAMOND_VERTICAL, DIAMOND_CENTER));
      appendOwned(composite, new Circle(CIRCLE_RADIUS, CIRCLE_CENTER));
      appendOwned(composite, new Ring(RING_OUTER_RADIUS, RING_INNER_RADIUS, RING_CENTER));
      appendOwned(composite, new Ellipse(ELLIPSE_HORIZONTAL, ELLIPSE_VERTICAL, ELLIPSE_CENTER));
      appendOwned(composite, new Triangle(TRIANGLE_FIRST, TRIANGLE_SECOND, TRIANGLE_THIRD));

      const char *const names[] = {"Rectangle", "Square", "Diamond", "Circle", "Ring", "Ellipse", "Triangle"};

      std::cout << std::fixed << std::setprecision(4);
      printReport("Shapes before scaling:", composite, names);

      double point_x = 0.0;
      double point_y = 0.0;
      double coefficient = 0.0;
      std::cout << "\nEnter the scaling point and the coefficient (x y coefficient): ";
      if (!(std::cin >> point_x >> point_y >> coefficient)) {
        std::cerr << "error: failed to read the scaling point and the coefficient\n";
        return 1;
      }
      if (!(coefficient > 0.0)) {
        std::cerr << "error: the scale coefficient must be positive\n";
        return 2;
      }

      Shape &polymorphic_shape = composite;
      scaleShape(polymorphic_shape, point_t{point_x, point_y}, coefficient);
      printReport("\nShapes after scaling:", composite, names);

      CompositeShape copy(composite);
      scaleShape(copy, point_t{point_x, point_y}, coefficient);
      std::cout << "\nDeep copy through clone(), then scaled again about the same point:\n";
      std::cout << "  copy total area = " << copy.getArea() << "\n";
      std::cout << "  copy common frame rect: ";
      printFrameRect(copy.getFrameRect());
      std::cout << "\n";
      std::cout << "  original total area = " << composite.getArea() << "\n";
      return 0;
    }
  }

  int run()
  {
    try {
      return runDemo();
    } catch (const std::exception &error) {
      std::cerr << "error: " << error.what() << "\n";
      return 1;
    } catch (...) {
      std::cerr << "error: unexpected exception\n";
      return 1;
    }
  }
}

int main()
{
  return sharov::run();
}
