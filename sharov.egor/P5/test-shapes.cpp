#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <vector>

#include <circle.hpp>
#include <diamond.hpp>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <ring.hpp>
#include <rubber.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>
#include <square.hpp>
#include <triangle.hpp>

static_assert(std::is_trivially_copyable< sharov::point_t >::value, "point_t must be trivially copyable");
static_assert(std::is_standard_layout< sharov::point_t >::value, "point_t must have the standard layout");
static_assert(std::is_trivially_copyable< sharov::rectangle_t >::value, "rectangle_t must be trivially copyable");
static_assert(std::is_standard_layout< sharov::rectangle_t >::value, "rectangle_t must have the standard layout");
static_assert(std::is_abstract< sharov::Shape >::value, "Shape must be an abstract interface");

namespace {
  constexpr int SHAPE_COUNT = 7;
  constexpr double TEST_EIGHT_POINT_ZERO = 8.0;
  constexpr double TEST_ELEVEN_POINT_ZERO = 11.0;
  constexpr double TEST_FIVE_POINT_ZERO = 5.0;
  constexpr double TEST_FOUR_POINT_ZERO = 4.0;
  constexpr double TEST_NINETEEN_POINT_ZERO = 19.0;
  constexpr double TEST_NINE_POINT_ZERO = 9.0;
  constexpr double TEST_ONE_POINT_FIVE = 1.5;
  constexpr double TEST_SEVEN_POINT_ZERO = 7.0;
  constexpr double TEST_SIXTEEN_POINT_ZERO = 16.0;
  constexpr double TEST_SIX_POINT_ZERO = 6.0;
  constexpr double TEST_TEN_POINT_FIVE = 10.5;
  constexpr double TEST_TEN_POINT_ZERO = 10.0;
  constexpr double TEST_THIRTEEN_POINT_FIVE = 13.5;
  constexpr double TEST_THIRTY_SIX_POINT_ZERO = 36.0;
  constexpr double TEST_THIRTY_TWO_POINT_ZERO = 32.0;
  constexpr double TEST_THREE_POINT_ZERO = 3.0;
  constexpr double TEST_TWELVE_POINT_ZERO = 12.0;
  constexpr double TEST_TWENTY_FOUR_POINT_ZERO = 24.0;
  constexpr double TEST_TWO_POINT_ZERO = 2.0;
  constexpr double TEST_ZERO_POINT_FIVE = 0.5;
  constexpr double TEST_ZERO_POINT_TWENTY_FIVE = 0.25;
  const double TOLERANCE = 1e-9;
  int g_check_count = 0;
  int g_failure_count = 0;
  int g_destroyed_count = 0;

  void checkClose(double actual, double expected, const char *const message)
  {
    ++g_check_count;
    if (std::fabs(actual - expected) > TOLERANCE) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": expected " << expected << ", got " << actual << "\n";
    }
  }

  void checkTrue(bool condition, const char *const message)
  {
    ++g_check_count;
    if (!condition) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << "\n";
    }
  }

  void checkPoint(const sharov::point_t &actual, const sharov::point_t &expected, const char *const message)
  {
    ++g_check_count;
    if (std::fabs(actual.x - expected.x) > TOLERANCE || std::fabs(actual.y - expected.y) > TOLERANCE) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": expected (" << expected.x << ", " << expected.y << "), got (" << actual.x
                << ", " << actual.y << ")\n";
    }
  }

  void checkFrameRect(const sharov::rectangle_t &actual, const sharov::rectangle_t &expected, const char *const message)
  {
    ++g_check_count;
    const bool matches = std::fabs(actual.width - expected.width) <= TOLERANCE
        && std::fabs(actual.height - expected.height) <= TOLERANCE
        && std::fabs(actual.pos.x - expected.pos.x) <= TOLERANCE
        && std::fabs(actual.pos.y - expected.pos.y) <= TOLERANCE;
    if (!matches) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": expected {width = " << expected.width << ", height = " << expected.height
                << ", pos = (" << expected.pos.x << ", " << expected.pos.y << ")}, got {width = " << actual.width
                << ", height = " << actual.height << ", pos = (" << actual.pos.x << ", " << actual.pos.y << ")}\n";
    }
  }

  template< typename Function >
  void checkInvalidArgument(Function function, const char *message)
  {
    ++g_check_count;
    try {
      function();
    } catch (const std::invalid_argument &) {
      return;
    } catch (...) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": unexpected exception type\n";
      return;
    }
    ++g_failure_count;
    std::cerr << "FAILED: " << message << ": std::invalid_argument was not thrown\n";
  }

  class DestructionProbe: public sharov::Shape {
  public:
    ~DestructionProbe() override
    {
      ++g_destroyed_count;
    }

    double getArea() const override
    {
      return 1.0;
    }

    sharov::rectangle_t getFrameRect() const override
    {
      return sharov::rectangle_t{1.0, 1.0, sharov::point_t{0.0, 0.0}};
    }

    void move(const sharov::point_t &) override
    {}

    void move(double, double) override
    {}

    void scale(double) override
    {}
  };

  void testRectangle()
  {
    sharov::Rectangle rectangle(TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{1.0, TEST_TWO_POINT_ZERO});
    checkClose(rectangle.getArea(), TEST_EIGHT_POINT_ZERO, "rectangle area");
    checkFrameRect(rectangle.getFrameRect(),
        sharov::rectangle_t{TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{1.0, TEST_TWO_POINT_ZERO}},
        "rectangle frame rect");

    rectangle.move(sharov::point_t{TEST_FIVE_POINT_ZERO, TEST_SIX_POINT_ZERO});
    checkFrameRect(rectangle.getFrameRect(),
        sharov::rectangle_t{
            TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_FIVE_POINT_ZERO, TEST_SIX_POINT_ZERO}},
        "rectangle move to point");

    rectangle.move(1.0, -1.0);
    checkFrameRect(rectangle.getFrameRect(),
        sharov::rectangle_t{
            TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO}},
        "rectangle move by offset");

    rectangle.scale(TEST_TWO_POINT_ZERO);
    checkClose(rectangle.getArea(), TEST_THIRTY_TWO_POINT_ZERO, "rectangle area after scaling");
    checkFrameRect(rectangle.getFrameRect(),
        sharov::rectangle_t{
            TEST_EIGHT_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO}},
        "rectangle frame rect after scaling");

    rectangle.scale(TEST_ZERO_POINT_TWENTY_FIVE);
    checkClose(rectangle.getArea(), TEST_TWO_POINT_ZERO, "rectangle area after the second scaling");
    checkFrameRect(rectangle.getFrameRect(),
        sharov::rectangle_t{TEST_TWO_POINT_ZERO, 1.0, sharov::point_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO}},
        "rectangle frame rect after the second scaling");

    checkInvalidArgument(
        []()
        {
          sharov::Rectangle const shape(0.0, 1.0, sharov::point_t{0.0, 0.0});
        },
        "rectangle zero width");
    checkInvalidArgument(
        []()
        {
          sharov::Rectangle const shape(-1.0, 1.0, sharov::point_t{0.0, 0.0});
        },
        "rectangle negative width");
    checkInvalidArgument(
        []()
        {
          sharov::Rectangle const shape(1.0, 0.0, sharov::point_t{0.0, 0.0});
        },
        "rectangle zero height");
    checkInvalidArgument(
        []()
        {
          sharov::Rectangle const shape(1.0, -2.0, sharov::point_t{0.0, 0.0});
        },
        "rectangle negative height");
    checkInvalidArgument(
        [&rectangle]()
        {
          rectangle.scale(0.0);
        },
        "rectangle zero scale coefficient");
    checkInvalidArgument(
        [&rectangle]()
        {
          rectangle.scale(-1.0);
        },
        "rectangle negative scale coefficient");
    checkClose(rectangle.getArea(), TEST_TWO_POINT_ZERO, "rectangle area is unchanged after a rejected scaling");
  }

  void testSquare()
  {
    sharov::Square square(TEST_THREE_POINT_ZERO, sharov::point_t{-1.0, TEST_FOUR_POINT_ZERO});
    checkClose(square.getArea(), TEST_NINE_POINT_ZERO, "square area");
    checkFrameRect(square.getFrameRect(),
        sharov::rectangle_t{TEST_THREE_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{-1.0, TEST_FOUR_POINT_ZERO}},
        "square frame rect");

    square.move(sharov::point_t{TEST_TWO_POINT_ZERO, TEST_TWO_POINT_ZERO});
    checkFrameRect(square.getFrameRect(),
        sharov::rectangle_t{
            TEST_THREE_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{TEST_TWO_POINT_ZERO, TEST_TWO_POINT_ZERO}},
        "square move to point");

    square.move(-TEST_THREE_POINT_ZERO, 1.0);
    checkFrameRect(square.getFrameRect(),
        sharov::rectangle_t{TEST_THREE_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{-1.0, TEST_THREE_POINT_ZERO}},
        "square move by offset");

    square.scale(TEST_TWO_POINT_ZERO);
    checkClose(square.getArea(), TEST_THIRTY_SIX_POINT_ZERO, "square area after scaling");
    checkFrameRect(square.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_SIX_POINT_ZERO, sharov::point_t{-1.0, TEST_THREE_POINT_ZERO}},
        "square frame rect after scaling");

    checkInvalidArgument(
        []()
        {
          sharov::Square const shape(0.0, sharov::point_t{0.0, 0.0});
        },
        "square zero side");
    checkInvalidArgument(
        []()
        {
          sharov::Square const shape(-2.0, sharov::point_t{0.0, 0.0});
        },
        "square negative side");
    checkInvalidArgument(
        [&square]()
        {
          square.scale(0.0);
        },
        "square zero scale coefficient");
    checkInvalidArgument(
        [&square]()
        {
          square.scale(-TEST_THREE_POINT_ZERO);
        },
        "square negative scale coefficient");
  }

  void testDiamond()
  {
    sharov::Diamond diamond(
        TEST_SIX_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{TEST_FOUR_POINT_ZERO, TEST_FIVE_POINT_ZERO});
    checkClose(diamond.getArea(), TEST_TWELVE_POINT_ZERO, "diamond area");
    checkFrameRect(diamond.getFrameRect(),
        sharov::rectangle_t{
            TEST_SIX_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{TEST_FOUR_POINT_ZERO, TEST_FIVE_POINT_ZERO}},
        "diamond frame rect");

    diamond.scale(TEST_ZERO_POINT_FIVE);
    checkClose(diamond.getArea(), TEST_THREE_POINT_ZERO, "diamond area after scaling");
    checkFrameRect(diamond.getFrameRect(),
        sharov::rectangle_t{
            TEST_THREE_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_FOUR_POINT_ZERO, TEST_FIVE_POINT_ZERO}},
        "diamond frame rect after scaling");

    diamond.move(-1.0, TEST_TWO_POINT_ZERO);
    checkFrameRect(diamond.getFrameRect(),
        sharov::rectangle_t{
            TEST_THREE_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_THREE_POINT_ZERO, TEST_SEVEN_POINT_ZERO}},
        "diamond move by offset");

    checkInvalidArgument(
        []()
        {
          sharov::Diamond const shape(0.0, 1.0, sharov::point_t{0.0, 0.0});
        },
        "diamond zero horizontal diagonal");
    checkInvalidArgument(
        []()
        {
          sharov::Diamond const shape(1.0, 0.0, sharov::point_t{0.0, 0.0});
        },
        "diamond zero vertical diagonal");
    checkInvalidArgument(
        []()
        {
          sharov::Diamond const shape(-2.0, 1.0, sharov::point_t{0.0, 0.0});
        },
        "diamond negative horizontal diagonal");
    checkInvalidArgument(
        [&diamond]()
        {
          diamond.scale(0.0);
        },
        "diamond zero scale coefficient");
  }

  void testCircle()
  {
    sharov::Circle circle(TEST_TWO_POINT_ZERO, sharov::point_t{1.0, -TEST_TWO_POINT_ZERO});
    checkClose(circle.getArea(), TEST_FOUR_POINT_ZERO * sharov::PI, "circle area");
    checkFrameRect(circle.getFrameRect(),
        sharov::rectangle_t{TEST_FOUR_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{1.0, -TEST_TWO_POINT_ZERO}},
        "circle frame rect");

    circle.scale(TEST_THREE_POINT_ZERO);
    checkClose(circle.getArea(), TEST_THIRTY_SIX_POINT_ZERO * sharov::PI, "circle area after scaling");
    checkFrameRect(circle.getFrameRect(),
        sharov::rectangle_t{TEST_TWELVE_POINT_ZERO, TEST_TWELVE_POINT_ZERO, sharov::point_t{1.0, -TEST_TWO_POINT_ZERO}},
        "circle frame rect after scaling");

    circle.move(sharov::point_t{-TEST_FIVE_POINT_ZERO, TEST_SEVEN_POINT_ZERO});
    checkFrameRect(circle.getFrameRect(),
        sharov::rectangle_t{TEST_TWELVE_POINT_ZERO, TEST_TWELVE_POINT_ZERO,
            sharov::point_t{-TEST_FIVE_POINT_ZERO, TEST_SEVEN_POINT_ZERO}},
        "circle move to point");

    checkInvalidArgument(
        []()
        {
          sharov::Circle const shape(0.0, sharov::point_t{0.0, 0.0});
        },
        "circle zero radius");
    checkInvalidArgument(
        []()
        {
          sharov::Circle const shape(-2.0, sharov::point_t{0.0, 0.0});
        },
        "circle negative radius");
    checkInvalidArgument(
        [&circle]()
        {
          circle.scale(0.0);
        },
        "circle zero scale coefficient");
  }

  void testRing()
  {
    sharov::Ring ring(
        TEST_FIVE_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO});
    checkClose(ring.getArea(), TEST_SIXTEEN_POINT_ZERO * sharov::PI, "ring area");
    checkFrameRect(ring.getFrameRect(),
        sharov::rectangle_t{
            TEST_TEN_POINT_ZERO, TEST_TEN_POINT_ZERO, sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO}},
        "ring frame rect");

    ring.scale(TEST_ZERO_POINT_FIVE);
    checkClose(ring.getArea(), TEST_FOUR_POINT_ZERO * sharov::PI, "ring area after scaling");
    checkFrameRect(ring.getFrameRect(),
        sharov::rectangle_t{
            TEST_FIVE_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO}},
        "ring frame rect after scaling");

    checkInvalidArgument(
        []()
        {
          sharov::Ring const shape(3.0, 5.0, sharov::point_t{0.0, 0.0});
        },
        "ring inner radius is greater than the outer one");
    checkInvalidArgument(
        []()
        {
          sharov::Ring const shape(5.0, 5.0, sharov::point_t{0.0, 0.0});
        },
        "ring radii are equal");
    checkInvalidArgument(
        []()
        {
          sharov::Ring const shape(0.0, 0.0, sharov::point_t{0.0, 0.0});
        },
        "ring zero radii");
    checkInvalidArgument(
        []()
        {
          sharov::Ring const shape(5.0, 0.0, sharov::point_t{0.0, 0.0});
        },
        "ring zero inner radius");
    checkInvalidArgument(
        []()
        {
          sharov::Ring const shape(5.0, -1.0, sharov::point_t{0.0, 0.0});
        },
        "ring negative inner radius");
    checkInvalidArgument(
        [&ring]()
        {
          ring.scale(0.0);
        },
        "ring zero scale coefficient");
  }

  void testRubber()
  {
    sharov::Rubber rubber(TEST_FIVE_POINT_ZERO, TEST_THREE_POINT_ZERO,
        sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO},
        sharov::point_t{-TEST_TWO_POINT_ZERO, -TEST_FOUR_POINT_ZERO});
    checkClose(rubber.getArea(), TEST_SIXTEEN_POINT_ZERO * sharov::PI, "rubber area");
    checkFrameRect(rubber.getFrameRect(),
        sharov::rectangle_t{
            TEST_TEN_POINT_ZERO, TEST_TEN_POINT_ZERO, sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO}},
        "rubber frame rect");

    rubber.move(sharov::point_t{1.0, 1.0});
    checkFrameRect(rubber.getFrameRect(),
        sharov::rectangle_t{TEST_TEN_POINT_ZERO, TEST_TEN_POINT_ZERO, sharov::point_t{0.0, 1.0}},
        "rubber frame rect after moving to a point");
    checkClose(rubber.getArea(), TEST_SIXTEEN_POINT_ZERO * sharov::PI, "rubber area after moving");

    rubber.move(1.0, -TEST_TWO_POINT_ZERO);
    checkFrameRect(rubber.getFrameRect(),
        sharov::rectangle_t{TEST_TEN_POINT_ZERO, TEST_TEN_POINT_ZERO, sharov::point_t{1.0, -1.0}},
        "rubber frame rect after shifting");

    rubber.scale(TEST_ZERO_POINT_FIVE);
    checkClose(rubber.getArea(), TEST_FOUR_POINT_ZERO * sharov::PI, "rubber area after scaling");
    checkFrameRect(rubber.getFrameRect(),
        sharov::rectangle_t{TEST_FIVE_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{TEST_ONE_POINT_FIVE, -1.0}},
        "rubber frame rect after scaling");

    checkInvalidArgument(
        []()
        {
          sharov::Rubber const shape(3.0, 5.0, sharov::point_t{0.0, 0.0}, sharov::point_t{0.5, 0.0});
        },
        "rubber inner radius is greater than the outer one");
    checkInvalidArgument(
        []()
        {
          sharov::Rubber const shape(5.0, 5.0, sharov::point_t{0.0, 0.0}, sharov::point_t{0.5, 0.0});
        },
        "rubber radii are equal");
    checkInvalidArgument(
        []()
        {
          sharov::Rubber const shape(5.0, 3.0, sharov::point_t{2.0, 2.0}, sharov::point_t{2.0, 2.0});
        },
        "rubber circles are coaxial");
    checkInvalidArgument(
        []()
        {
          sharov::Rubber const shape(5.0, 3.0, sharov::point_t{0.0, 0.0}, sharov::point_t{3.0, 0.0});
        },
        "rubber inner circle does not lie inside the outer one");
    checkInvalidArgument(
        []()
        {
          sharov::Rubber const shape(0.0, 0.0, sharov::point_t{0.0, 0.0}, sharov::point_t{0.5, 0.0});
        },
        "rubber zero radii");
    checkInvalidArgument(
        []()
        {
          sharov::Rubber const shape(5.0, -1.0, sharov::point_t{0.0, 0.0}, sharov::point_t{0.5, 0.0});
        },
        "rubber negative inner radius");
    checkInvalidArgument(
        [&rubber]()
        {
          rubber.scale(0.0);
        },
        "rubber zero scale coefficient");
  }

  void testEllipse()
  {
    sharov::Ellipse ellipse(
        TEST_THREE_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_SIX_POINT_ZERO, -TEST_THREE_POINT_ZERO});
    checkClose(ellipse.getArea(), TEST_SIX_POINT_ZERO * sharov::PI, "ellipse area");
    checkFrameRect(ellipse.getFrameRect(),
        sharov::rectangle_t{
            TEST_SIX_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{TEST_SIX_POINT_ZERO, -TEST_THREE_POINT_ZERO}},
        "ellipse frame rect");

    ellipse.scale(TEST_TWO_POINT_ZERO);
    checkClose(ellipse.getArea(), TEST_TWENTY_FOUR_POINT_ZERO * sharov::PI, "ellipse area after scaling");
    checkFrameRect(ellipse.getFrameRect(),
        sharov::rectangle_t{TEST_TWELVE_POINT_ZERO, TEST_EIGHT_POINT_ZERO,
            sharov::point_t{TEST_SIX_POINT_ZERO, -TEST_THREE_POINT_ZERO}},
        "ellipse frame rect after scaling");

    ellipse.move(TEST_TWO_POINT_ZERO, TEST_THREE_POINT_ZERO);
    checkFrameRect(ellipse.getFrameRect(),
        sharov::rectangle_t{TEST_TWELVE_POINT_ZERO, TEST_EIGHT_POINT_ZERO, sharov::point_t{TEST_EIGHT_POINT_ZERO, 0.0}},
        "ellipse move by offset");

    checkInvalidArgument(
        []()
        {
          sharov::Ellipse const shape(0.0, 1.0, sharov::point_t{0.0, 0.0});
        },
        "ellipse zero horizontal radius");
    checkInvalidArgument(
        []()
        {
          sharov::Ellipse const shape(1.0, 0.0, sharov::point_t{0.0, 0.0});
        },
        "ellipse zero vertical radius");
    checkInvalidArgument(
        []()
        {
          sharov::Ellipse const shape(-1.0, 2.0, sharov::point_t{0.0, 0.0});
        },
        "ellipse negative horizontal radius");
    checkInvalidArgument(
        [&ellipse]()
        {
          ellipse.scale(-1.0);
        },
        "ellipse negative scale coefficient");
  }

  void testTriangle()
  {
    sharov::Triangle triangle(sharov::point_t{0.0, 0.0}, sharov::point_t{TEST_FOUR_POINT_ZERO, 0.0},
        sharov::point_t{0.0, TEST_THREE_POINT_ZERO});
    checkClose(triangle.getArea(), TEST_SIX_POINT_ZERO, "triangle area");
    checkFrameRect(triangle.getFrameRect(),
        sharov::rectangle_t{
            TEST_FOUR_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{TEST_TWO_POINT_ZERO, TEST_ONE_POINT_FIVE}},
        "triangle frame rect");

    triangle.move(sharov::point_t{TEST_TEN_POINT_ZERO, TEST_TEN_POINT_ZERO});
    checkFrameRect(triangle.getFrameRect(),
        sharov::rectangle_t{TEST_FOUR_POINT_ZERO, TEST_THREE_POINT_ZERO,
            sharov::point_t{TEST_TEN_POINT_ZERO + TEST_TWO_POINT_ZERO / TEST_THREE_POINT_ZERO, TEST_TEN_POINT_FIVE}},
        "triangle move to point keeps the centroid");

    triangle.scale(TEST_TWO_POINT_ZERO);
    checkClose(triangle.getArea(), TEST_TWENTY_FOUR_POINT_ZERO, "triangle area after scaling");
    checkFrameRect(triangle.getFrameRect(),
        sharov::rectangle_t{TEST_EIGHT_POINT_ZERO, TEST_SIX_POINT_ZERO,
            sharov::point_t{
                TEST_TEN_POINT_ZERO + TEST_FOUR_POINT_ZERO / TEST_THREE_POINT_ZERO, TEST_ELEVEN_POINT_ZERO}},
        "triangle frame rect after scaling about the centroid");

    sharov::Triangle const reversed(sharov::point_t{0.0, 0.0}, sharov::point_t{0.0, 3.0}, sharov::point_t{4.0, 0.0});
    checkClose(reversed.getArea(), TEST_SIX_POINT_ZERO, "triangle area does not depend on the vertex order");

    checkInvalidArgument(
        []()
        {
          sharov::Triangle const shape(sharov::point_t{0.0, 0.0}, sharov::point_t{1.0, 1.0}, sharov::point_t{2.0, 2.0});
        },
        "triangle with collinear vertices");
    checkInvalidArgument(
        []()
        {
          sharov::Triangle const shape(sharov::point_t{1.0, 1.0}, sharov::point_t{1.0, 1.0}, sharov::point_t{2.0, 2.0});
        },
        "triangle with coincident vertices");
    checkInvalidArgument(
        [&triangle]()
        {
          triangle.scale(0.0);
        },
        "triangle zero scale coefficient");
    checkInvalidArgument(
        [&triangle]()
        {
          triangle.scale(-TEST_TWO_POINT_ZERO);
        },
        "triangle negative scale coefficient");
    checkClose(triangle.getArea(), TEST_TWENTY_FOUR_POINT_ZERO, "triangle area is unchanged after a rejected scaling");
  }

  void testPolymorphism()
  {
    sharov::Rectangle rectangle(TEST_SIX_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{-TEST_SIX_POINT_ZERO, 1.0});
    sharov::Square square(TEST_THREE_POINT_ZERO, sharov::point_t{-1.0, TEST_FOUR_POINT_ZERO});
    sharov::Diamond diamond(
        TEST_FIVE_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{TEST_FOUR_POINT_ZERO, TEST_FIVE_POINT_ZERO});
    sharov::Circle circle(TEST_TWO_POINT_ZERO, sharov::point_t{1.0, -TEST_TWO_POINT_ZERO});
    sharov::Ring ring(
        TEST_THREE_POINT_ZERO, TEST_ONE_POINT_FIVE, sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO});
    sharov::Ellipse ellipse(
        TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_SIX_POINT_ZERO, -TEST_THREE_POINT_ZERO});
    sharov::Triangle triangle(sharov::point_t{0.0, 0.0}, sharov::point_t{TEST_FOUR_POINT_ZERO, 0.0},
        sharov::point_t{0.0, TEST_THREE_POINT_ZERO});

    sharov::Shape *const shapes[] = {&rectangle, &square, &diamond, &circle, &ring, &ellipse, &triangle};
    const int shapeCount = static_cast< int >(sizeof(shapes) / sizeof(shapes[0]));
    checkTrue(shapeCount == SHAPE_COUNT, "the polymorphic array contains every implemented shape");

    double total_area = 0.0;
    for (int i = 0; i < shapeCount; ++i) {
      total_area += shapes[i]->getArea();
    }
    const double expectedTotalArea = 24.0 + 9.0 + 7.5 + 4.0 * sharov::PI + 6.75 * sharov::PI + 8.0 * sharov::PI + 6.0;
    checkClose(total_area, expectedTotalArea, "total area of the polymorphic array");

    double minimum_x = 0.0;
    double maximum_x = 0.0;
    double minimum_y = 0.0;
    double maximum_y = 0.0;
    for (int i = 0; i < shapeCount; ++i) {
      const sharov::rectangle_t frame_rect = shapes[i]->getFrameRect();
      const double left = frame_rect.pos.x - frame_rect.width / 2.0;
      const double right = frame_rect.pos.x + frame_rect.width / 2.0;
      const double bottom = frame_rect.pos.y - frame_rect.height / 2.0;
      const double top = frame_rect.pos.y + frame_rect.height / 2.0;
      if (i == 0 || left < minimum_x) {
        minimum_x = left;
      }
      if (i == 0 || right > maximum_x) {
        maximum_x = right;
      }
      if (i == 0 || bottom < minimum_y) {
        minimum_y = bottom;
      }
      if (i == 0 || top > maximum_y) {
        maximum_y = top;
      }
    }
    const sharov::rectangle_t commonFrameRect{maximum_x - minimum_x, maximum_y - minimum_y,
        sharov::point_t{(minimum_x + maximum_x) / 2.0, (minimum_y + maximum_y) / 2.0}};
    checkFrameRect(commonFrameRect,
        sharov::rectangle_t{TEST_NINETEEN_POINT_ZERO, TEST_THIRTEEN_POINT_FIVE,
            sharov::point_t{TEST_ZERO_POINT_FIVE, -TEST_ZERO_POINT_TWENTY_FIVE}},
        "common frame rect of the polymorphic array");
  }

  void testScalingAboutExternalPoint()
  {
    sharov::Rectangle rectangle(TEST_SIX_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{-TEST_SIX_POINT_ZERO, 1.0});
    sharov::Square square(TEST_THREE_POINT_ZERO, sharov::point_t{-1.0, TEST_FOUR_POINT_ZERO});
    sharov::Diamond diamond(
        TEST_FIVE_POINT_ZERO, TEST_THREE_POINT_ZERO, sharov::point_t{TEST_FOUR_POINT_ZERO, TEST_FIVE_POINT_ZERO});
    sharov::Circle circle(TEST_TWO_POINT_ZERO, sharov::point_t{1.0, -TEST_TWO_POINT_ZERO});
    sharov::Ring ring(
        TEST_THREE_POINT_ZERO, TEST_ONE_POINT_FIVE, sharov::point_t{-TEST_THREE_POINT_ZERO, -TEST_FOUR_POINT_ZERO});
    sharov::Ellipse ellipse(
        TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_SIX_POINT_ZERO, -TEST_THREE_POINT_ZERO});
    sharov::Triangle triangle(sharov::point_t{0.0, 0.0}, sharov::point_t{TEST_FOUR_POINT_ZERO, 0.0},
        sharov::point_t{0.0, TEST_THREE_POINT_ZERO});

    sharov::Shape *const shapes[] = {&rectangle, &square, &diamond, &circle, &ring, &ellipse, &triangle};
    const int shapeCount = static_cast< int >(sizeof(shapes) / sizeof(shapes[0]));
    const sharov::point_t point{3.0, -2.0};
    const double coefficient = 2.5;

    std::vector< double > areas(shapeCount);
    std::vector< sharov::rectangle_t > frames(shapeCount);
    for (int i = 0; i < shapeCount; ++i) {
      areas[i] = shapes[i]->getArea();
      frames[i] = shapes[i]->getFrameRect();
    }

    for (int i = 0; i < shapeCount; ++i) {
      sharov::Shape &shape = *shapes[i];
      const sharov::point_t center = shape.getFrameRect().pos;
      shape.move(sharov::point_t{point.x - center.x, point.y - center.y});
      shape.scale(coefficient);
      const sharov::point_t scaledCenter = shape.getFrameRect().pos;
      const sharov::point_t targetCenter{
          point.x + (center.x - point.x) * coefficient, point.y + (center.y - point.y) * coefficient};
      shape.move(targetCenter.x - scaledCenter.x, targetCenter.y - scaledCenter.y);
    }

    for (int i = 0; i < shapeCount; ++i) {
      const sharov::rectangle_t actualFrame = shapes[i]->getFrameRect();
      const sharov::point_t expectedCenter{
          point.x + (frames[i].pos.x - point.x) * coefficient, point.y + (frames[i].pos.y - point.y) * coefficient};
      checkPoint(actualFrame.pos, expectedCenter, "frame center after scaling about an external point");
      checkClose(actualFrame.width, frames[i].width * coefficient, "frame width after scaling about an external point");
      checkClose(
          actualFrame.height, frames[i].height * coefficient, "frame height after scaling about an external point");
      checkClose(
          shapes[i]->getArea(), areas[i] * coefficient * coefficient, "area after scaling about an external point");
    }
  }

  void testVirtualDestructor()
  {
    g_destroyed_count = 0;
    const sharov::Shape *const shape = new DestructionProbe();
    delete shape;
    checkTrue(g_destroyed_count == 1, "the virtual destructor is called through a Shape pointer");
  }
}

int main()
{
  testRectangle();
  testSquare();
  testDiamond();
  testCircle();
  testRing();
  testRubber();
  testEllipse();
  testTriangle();
  testPolymorphism();
  testScalingAboutExternalPoint();
  testVirtualDestructor();

  std::cout << "checks: " << g_check_count << ", failures: " << g_failure_count << "\n";
  return g_failure_count == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
