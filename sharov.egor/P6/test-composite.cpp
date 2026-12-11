#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "../common/circle.hpp"
#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "../common/triangle.hpp"

#include "composite-shape.hpp"

static_assert(std::is_abstract< sharov::Shape >::value, "Shape must remain an abstract interface");
static_assert(std::has_virtual_destructor< sharov::Shape >::value, "Shape must have a virtual destructor");
static_assert(std::is_base_of< sharov::Shape, sharov::CompositeShape >::value,
    "CompositeShape must implement the Shape interface");
static_assert(!std::is_abstract< sharov::CompositeShape >::value, "CompositeShape must be instantiable");
static_assert(std::is_nothrow_move_constructible< sharov::CompositeShape >::value,
    "the move constructor of CompositeShape must not throw");
static_assert(std::is_nothrow_move_assignable< sharov::CompositeShape >::value,
    "the move assignment of CompositeShape must not throw");

namespace {
  const double TOLERANCE = 1e-9;
  constexpr double TEST_ZERO_POINT_FIVE = 0.5;
  constexpr double TEST_ONE_POINT_FIVE = 1.5;
  constexpr double TEST_TWO_POINT_ZERO = 2.0;
  constexpr double TEST_THREE_POINT_ZERO = 3.0;
  constexpr double TEST_FOUR_POINT_ZERO = 4.0;
  constexpr int TEST_FIVE = 5;
  constexpr double TEST_FIVE_POINT_ZERO = 5.0;
  constexpr int TEST_SIX = 6;
  constexpr double TEST_SIX_POINT_ZERO = 6.0;
  constexpr double TEST_SEVEN_POINT_ZERO = 7.0;
  constexpr int TEST_EIGHT = 8;
  constexpr double TEST_EIGHT_POINT_ZERO = 8.0;
  constexpr double TEST_NINE_POINT_ZERO = 9.0;
  constexpr double TEST_TEN_POINT_ZERO = 10.0;
  constexpr double TEST_TWELVE_POINT_ZERO = 12.0;
  constexpr double TEST_FIFTEEN_POINT_ZERO = 15.0;
  constexpr double TEST_EIGHTEEN_POINT_ZERO = 18.0;
  constexpr double TEST_TWENTY_POINT_ZERO = 20.0;
  constexpr double TEST_TWENTY_FOUR_POINT_ZERO = 24.0;
  constexpr double TEST_THIRTY_POINT_ZERO = 30.0;
  constexpr double TEST_FORTY_POINT_ZERO = 40.0;
  constexpr double TEST_FIFTY_POINT_ZERO = 50.0;
  int g_check_count = 0;
  int g_failure_count = 0;
  int g_destroyed_count = 0;

  void checkTrue(bool condition, const char *const message)
  {
    ++g_check_count;
    if (!condition) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << "\n";
    }
  }

  void checkClose(double actual, double expected, const char *const message)
  {
    ++g_check_count;
    if (std::fabs(actual - expected) > TOLERANCE) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": expected " << expected << ", got " << actual << "\n";
    }
  }

  void checkSize(std::size_t actual, std::size_t expected, const char *const message)
  {
    ++g_check_count;
    if (actual != expected) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": expected " << expected << ", got " << actual << "\n";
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

  template< typename Exception, typename Function >
  void checkThrows(Function function, const char *message)
  {
    ++g_check_count;
    try {
      function();
    } catch (const Exception &) {
      return;
    } catch (...) {
      ++g_failure_count;
      std::cerr << "FAILED: " << message << ": unexpected exception type\n";
      return;
    }
    ++g_failure_count;
    std::cerr << "FAILED: " << message << ": an exception was not thrown\n";
  }

  class ProbeShape: public sharov::Shape {
  public:
    ProbeShape(double area, int identifier):
      area_(area),
      identifier_(identifier)
    {}

    ~ProbeShape() override
    {
      ++g_destroyed_count;
    }

    double getArea() const override
    {
      return area_;
    }

    sharov::rectangle_t getFrameRect() const override
    {
      return sharov::rectangle_t{0.0, 0.0, sharov::point_t{0.0, 0.0}};
    }

    void move(const sharov::point_t &) override
    {}

    void move(double, double) override
    {}

    void scale(double) override
    {}

    sharov::Shape *clone() const override
    {
      return new ProbeShape(area_, identifier_);
    }

    int getIdentifier() const
    {
      return identifier_;
    }

  private:
    double area_;
    int identifier_;
  };

  sharov::CompositeShape makeRectangleAndCircle()
  {
    sharov::CompositeShape composite;
    composite.append(new sharov::Rectangle(TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{-1.0, 0.0}));
    composite.append(new sharov::Circle(1.0, sharov::point_t{TEST_TWO_POINT_ZERO, TEST_THREE_POINT_ZERO}));
    return composite;
  }

  sharov::CompositeShape makeThreeShapes()
  {
    sharov::CompositeShape composite;
    composite.append(new sharov::Rectangle(TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{-1.0, 0.0}));
    composite.append(new sharov::Circle(1.0, sharov::point_t{TEST_TWO_POINT_ZERO, TEST_THREE_POINT_ZERO}));
    composite.append(new sharov::Square(TEST_TWO_POINT_ZERO, sharov::point_t{0.0, -TEST_THREE_POINT_ZERO}));
    return composite;
  }

  void testDefaultConstruction()
  {
    sharov::CompositeShape composite;
    checkSize(composite.size(), 0, "a default constructed composite is empty");
    checkTrue(composite.empty(), "a default constructed composite reports empty");
    checkTrue(composite.capacity() >= composite.size(), "the capacity is never less than the size");
    checkClose(composite.getArea(), 0.0, "the area of an empty composite is zero");
    checkThrows< std::logic_error >(
        [&composite]
        {
          composite.getFrameRect();
        },
        "getFrameRect() of an empty composite reports an error");
    checkThrows< std::logic_error >(
        [&composite]
        {
          static_cast< const sharov::CompositeShape & >(composite).getFrameRect();
        },
        "the const getFrameRect() of an empty composite reports an error");
  }

  void testAppendAndPreappend()
  {
    sharov::CompositeShape composite;
    composite.append(new ProbeShape(TEST_TEN_POINT_ZERO, 1));
    composite.append(new ProbeShape(TEST_TWENTY_POINT_ZERO, 2));
    composite.preappend(new ProbeShape(TEST_THIRTY_POINT_ZERO, 3));

    checkSize(composite.size(), 3, "three shapes are stored");
    checkClose(composite.at(0).getArea(), TEST_THIRTY_POINT_ZERO, "preappend() inserts at the beginning");
    checkClose(composite.at(1).getArea(), TEST_TEN_POINT_ZERO, "the first append() keeps its position");
    checkClose(composite.at(2).getArea(), TEST_TWENTY_POINT_ZERO, "the second append() keeps its position");
    checkClose(composite.first().getArea(), TEST_THIRTY_POINT_ZERO, "first() returns the first shape");
    checkClose(composite.last().getArea(), TEST_TWENTY_POINT_ZERO, "last() returns the last shape");
    checkTrue(!composite.empty(), "a filled composite is not empty");
  }

  void testAddAtPosition()
  {
    sharov::CompositeShape composite;
    composite.append(new ProbeShape(TEST_TEN_POINT_ZERO, 1));
    composite.append(new ProbeShape(TEST_TWENTY_POINT_ZERO, 2));
    composite.append(new ProbeShape(TEST_THIRTY_POINT_ZERO, 3));

    composite.add(0, new ProbeShape(TEST_FIVE_POINT_ZERO, 4));
    checkClose(composite.at(0).getArea(), TEST_FIVE_POINT_ZERO, "add(0, shape) inserts at the beginning");

    composite.add(composite.size(), new ProbeShape(TEST_FORTY_POINT_ZERO, TEST_FIVE));
    checkClose(composite.last().getArea(), TEST_FORTY_POINT_ZERO, "add(size(), shape) appends");

    composite.add(2, new ProbeShape(TEST_FIFTEEN_POINT_ZERO, TEST_SIX));
    checkSize(composite.size(), TEST_SIX, "all shapes are stored after add()");
    checkClose(composite.at(0).getArea(), TEST_FIVE_POINT_ZERO, "the order after add() is correct (0)");
    checkClose(composite.at(1).getArea(), TEST_TEN_POINT_ZERO, "the order after add() is correct (1)");
    checkClose(composite.at(2).getArea(), TEST_FIFTEEN_POINT_ZERO, "the order after add() is correct (2)");
    checkClose(composite.at(3).getArea(), TEST_TWENTY_POINT_ZERO, "the order after add() is correct (3)");
    checkClose(composite.at(4).getArea(), TEST_THIRTY_POINT_ZERO, "the order after add() is correct (4)");
    checkClose(composite.at(TEST_FIVE).getArea(), TEST_FORTY_POINT_ZERO, "the order after add() is correct (5)");

    ProbeShape *const rejected = new ProbeShape(99.0, 7);
    checkThrows< std::out_of_range >(
        [&composite, rejected]
        {
          composite.add(composite.size() + 1, rejected);
        },
        "add() rejects an index greater than size()");
    delete rejected;
    checkSize(composite.size(), TEST_SIX, "a rejected add() does not change the size");
  }

  void testAtAndGet()
  {
    sharov::CompositeShape composite;
    composite.append(new ProbeShape(TEST_TEN_POINT_ZERO, 1));
    composite.append(new ProbeShape(TEST_TWENTY_POINT_ZERO, 2));
    composite.append(new ProbeShape(TEST_THIRTY_POINT_ZERO, 3));

    checkTrue(&composite.at(0) == &composite.get(0), "at() and get() return the same object (0)");
    checkTrue(&composite.at(2) == &composite.get(2), "at() and get() return the same object (2)");
    checkClose(composite.get(1).getArea(), TEST_TWENTY_POINT_ZERO, "get() returns the shape under the index");

    const ProbeShape *const storedProbe = dynamic_cast< const ProbeShape * >(&composite.get(2));
    checkTrue(storedProbe != nullptr, "get() returns the stored polymorphic object");
    checkTrue(storedProbe != nullptr && storedProbe->getIdentifier() == 3, "get() returns the shape with its identity");

    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.at(composite.size());
        },
        "at(size()) throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.at(composite.size() + 10);
        },
        "at() throws std::out_of_range for a far index");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          static_cast< const sharov::CompositeShape & >(composite).at(3);
        },
        "the const at() throws std::out_of_range for an invalid index");
    checkSize(composite.size(), 3, "a rejected at() does not change the composite");
    checkClose(composite.at(0).getArea(), TEST_TEN_POINT_ZERO, "a rejected at() does not reorder the shapes");
    checkClose(composite.at(1).getArea(), TEST_TWENTY_POINT_ZERO, "a rejected at() keeps the shapes intact");
    checkClose(composite.at(2).getArea(), TEST_THIRTY_POINT_ZERO, "a rejected at() keeps the tail intact");
  }

  void testRemove()
  {
    sharov::CompositeShape composite;
    composite.append(new ProbeShape(TEST_TEN_POINT_ZERO, 1));
    composite.append(new ProbeShape(TEST_TWENTY_POINT_ZERO, 2));
    composite.append(new ProbeShape(TEST_THIRTY_POINT_ZERO, 3));

    g_destroyed_count = 0;
    composite.remove(1);
    checkSize(composite.size(), 2, "remove() reduces the size");
    checkClose(composite.at(0).getArea(), TEST_TEN_POINT_ZERO, "remove() keeps the preceding shapes");
    checkClose(composite.at(1).getArea(), TEST_THIRTY_POINT_ZERO, "remove() shifts the following shapes");
    checkTrue(g_destroyed_count == 1, "remove() releases the removed shape");

    composite.remove(composite.size() - 1);
    checkClose(composite.last().getArea(), TEST_TEN_POINT_ZERO, "remove(size() - 1) removes the last shape");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.remove(composite.size());
        },
        "remove() throws std::out_of_range for an invalid index");
    checkSize(composite.size(), 1, "a rejected remove() does not change the size");
  }

  void testDropFirstAndDropLast()
  {
    sharov::CompositeShape composite;
    composite.append(new ProbeShape(TEST_TEN_POINT_ZERO, 1));
    composite.append(new ProbeShape(TEST_TWENTY_POINT_ZERO, 2));
    composite.append(new ProbeShape(TEST_THIRTY_POINT_ZERO, 3));

    g_destroyed_count = 0;
    composite.dropFirst();
    checkSize(composite.size(), 2, "dropFirst() reduces the size");
    checkClose(composite.first().getArea(), TEST_TWENTY_POINT_ZERO, "dropFirst() removes the first shape");
    checkTrue(g_destroyed_count == 1, "dropFirst() releases the dropped shape");

    composite.dropLast();
    checkSize(composite.size(), 1, "dropLast() reduces the size");
    checkClose(composite.last().getArea(), TEST_TWENTY_POINT_ZERO, "dropLast() removes the last shape");
    checkTrue(g_destroyed_count == 2, "dropLast() releases the dropped shape");

    composite.dropLast();
    checkTrue(composite.empty(), "dropLast() on a single shape empties the composite");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.dropFirst();
        },
        "dropFirst() on an empty composite throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.dropLast();
        },
        "dropLast() on an empty composite throws std::out_of_range");
  }

  void testClear()
  {
    sharov::CompositeShape composite;
    composite.append(new ProbeShape(TEST_TEN_POINT_ZERO, 1));
    composite.append(new ProbeShape(TEST_TWENTY_POINT_ZERO, 2));
    composite.append(new ProbeShape(TEST_THIRTY_POINT_ZERO, 3));

    g_destroyed_count = 0;
    composite.clear();
    checkSize(composite.size(), 0, "clear() removes every shape");
    checkTrue(composite.empty(), "clear() makes the composite empty");
    checkSize(composite.capacity(), 0, "clear() releases the storage");
    checkClose(composite.getArea(), 0.0, "clear() resets the area");
    checkTrue(g_destroyed_count == 3, "clear() releases every owned shape");

    composite.append(new ProbeShape(TEST_SEVEN_POINT_ZERO, 4));
    checkClose(composite.first().getArea(), TEST_SEVEN_POINT_ZERO, "the composite is reusable after clear()");
  }

  void testCopyConstructor()
  {
    sharov::CompositeShape original = makeRectangleAndCircle();
    g_destroyed_count = 0;
    sharov::CompositeShape copy(original);

    checkSize(copy.size(), 2, "the copy has the same number of shapes");
    checkClose(copy.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "the copy has the same area");
    checkFrameRect(copy.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "the copy has the same frame rect");
    checkTrue(&copy.at(0) != &original.at(0), "the copy owns different shape objects");
    checkTrue(&copy.at(1) != &original.at(1), "the copy owns different shape objects (second)");
    checkTrue(g_destroyed_count == 0, "the copy constructor does not release the source shapes");

    copy.move(100.0, TEST_FIFTY_POINT_ZERO);
    checkFrameRect(original.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "moving the copy leaves the original untouched");
    checkClose(
        original.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "moving the copy leaves the original area intact");

    copy.scale(TEST_TWO_POINT_ZERO);
    checkClose(copy.getArea(), TEST_FOUR_POINT_ZERO * (TEST_EIGHT_POINT_ZERO + sharov::PI),
        "the copy is scaled independently");
    checkClose(
        original.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "scaling the copy leaves the original area intact");
  }

  void testCopyAssignment()
  {
    sharov::CompositeShape source = makeRectangleAndCircle();
    sharov::CompositeShape target;
    target.append(new ProbeShape(1.0, 1));
    target.append(new ProbeShape(TEST_TWO_POINT_ZERO, 2));

    g_destroyed_count = 0;
    target = source;
    checkTrue(g_destroyed_count == 2, "copy assignment releases the previously owned shapes");
    checkSize(target.size(), 2, "copy assignment copies the number of shapes");
    checkClose(target.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "copy assignment copies the area");
    checkTrue(&target.at(0) != &source.at(0), "copy assignment performs a deep copy");

    target.move(-TEST_FIVE_POINT_ZERO, -TEST_FIVE_POINT_ZERO);
    checkFrameRect(source.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "moving the assigned copy leaves the source untouched");

    sharov::CompositeShape const &same_composite = target;
    target = same_composite;
    checkSize(target.size(), 2, "self assignment keeps the number of shapes");
    checkClose(target.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "self assignment keeps the area");
  }

  void testMoveConstructor()
  {
    sharov::CompositeShape source = makeRectangleAndCircle();
    const sharov::Shape *const firstAddress = &source.at(0);
    const sharov::Shape *const secondAddress = &source.at(1);
    g_destroyed_count = 0;

    sharov::CompositeShape moved(std::move(source));
    checkSize(moved.size(), 2, "the move constructor transfers the shapes");
    checkClose(moved.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "the move constructor transfers the area");
    checkTrue(&moved.at(0) == firstAddress, "the move constructor reuses the allocated shapes (0)");
    checkTrue(&moved.at(1) == secondAddress, "the move constructor reuses the allocated shapes (1)");
    checkTrue(source.empty(), "the moved-from composite is empty");
    checkSize(source.size(), 0, "the moved-from composite has no shapes");
    checkTrue(g_destroyed_count == 0, "the move constructor neither clones nor releases the shapes");
    checkThrows< std::logic_error >(
        [&source]
        {
          source.getFrameRect();
        },
        "the moved-from composite has no frame rect");
  }

  void testMoveAssignment()
  {
    sharov::CompositeShape source = makeRectangleAndCircle();
    const sharov::Shape *const firstAddress = &source.at(0);
    sharov::CompositeShape target;
    target.append(new ProbeShape(1.0, 1));
    target.append(new ProbeShape(TEST_TWO_POINT_ZERO, 2));
    target.append(new ProbeShape(TEST_THREE_POINT_ZERO, 3));

    g_destroyed_count = 0;
    target = std::move(source);
    checkTrue(g_destroyed_count == 3, "move assignment releases the previously owned shapes");
    checkSize(target.size(), 2, "move assignment transfers the shapes");
    checkTrue(&target.at(0) == firstAddress, "move assignment reuses the allocated shapes");
    checkClose(target.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "move assignment transfers the area");
    checkTrue(source.empty(), "the moved-from composite is empty after move assignment");

    sharov::CompositeShape empty;
    target = std::move(empty);
    checkTrue(target.empty(), "move assignment from an empty composite empties the target");
    checkSize(target.capacity(), 0, "move assignment from an empty composite resets the capacity");
  }

  void testEmptyAccessorsThrow()
  {
    sharov::CompositeShape composite;
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.first();
        },
        "first() of an empty composite throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.last();
        },
        "last() of an empty composite throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          static_cast< const sharov::CompositeShape & >(composite).first();
        },
        "the const first() of an empty composite throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          static_cast< const sharov::CompositeShape & >(composite).last();
        },
        "the const last() of an empty composite throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.at(0);
        },
        "at(0) of an empty composite throws std::out_of_range");
    checkThrows< std::out_of_range >(
        [&composite]
        {
          composite.remove(0);
        },
        "remove(0) of an empty composite throws std::out_of_range");
  }

  void testArea()
  {
    sharov::CompositeShape composite = makeThreeShapes();
    checkClose(composite.getArea(), TEST_TWELVE_POINT_ZERO + sharov::PI, "the area is the sum of the shape areas");

    composite.remove(1);
    checkClose(composite.getArea(), TEST_TWELVE_POINT_ZERO, "the area follows the removal");

    composite.dropFirst();
    checkClose(composite.getArea(), TEST_FOUR_POINT_ZERO, "the area follows dropFirst()");

    const sharov::Shape &polymorphic = composite;
    checkClose(polymorphic.getArea(), TEST_FOUR_POINT_ZERO, "the area is available through the Shape interface");
  }

  void testFrameRect()
  {
    sharov::CompositeShape composite = makeRectangleAndCircle();
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "the frame rect encloses both shapes");

    composite.append(new sharov::Square(TEST_TWO_POINT_ZERO, sharov::point_t{0.0, -TEST_THREE_POINT_ZERO}));
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_EIGHT_POINT_ZERO, sharov::point_t{0.0, 0.0}},
        "the frame rect follows the added shape");

    sharov::CompositeShape single;
    single.append(new sharov::Rectangle(TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{-1.0, 0.0}));
    checkFrameRect(single.getFrameRect(),
        sharov::rectangle_t{TEST_FOUR_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{-1.0, 0.0}},
        "the frame rect of a single shape equals the shape frame rect");

    const sharov::Shape &polymorphic = composite;
    checkFrameRect(polymorphic.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_EIGHT_POINT_ZERO, sharov::point_t{0.0, 0.0}},
        "the frame rect is available through the Shape interface");
  }

  void testMoveShiftsAllShapes()
  {
    sharov::CompositeShape composite = makeThreeShapes();
    sharov::rectangle_t before[3];
    for (std::size_t i = 0; i < 3; ++i) {
      before[i] = composite.at(i).getFrameRect();
    }

    composite.move(TEST_TEN_POINT_ZERO, -TEST_FIVE_POINT_ZERO);
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{
            TEST_SIX_POINT_ZERO, TEST_EIGHT_POINT_ZERO, sharov::point_t{TEST_TEN_POINT_ZERO, -TEST_FIVE_POINT_ZERO}},
        "move(dx, dy) shifts the whole composite");
    for (std::size_t i = 0; i < 3; ++i) {
      const sharov::rectangle_t actual = composite.at(i).getFrameRect();
      checkPoint(actual.pos,
          sharov::point_t{before[i].pos.x + TEST_TEN_POINT_ZERO, before[i].pos.y - TEST_FIVE_POINT_ZERO},
          "move(dx, dy) shifts every shape");
      checkClose(actual.width, before[i].width, "move(dx, dy) keeps the shape width");
      checkClose(actual.height, before[i].height, "move(dx, dy) keeps the shape height");
    }
    checkClose(composite.getArea(), TEST_TWELVE_POINT_ZERO + sharov::PI, "move(dx, dy) keeps the area");

    for (std::size_t i = 0; i < 3; ++i) {
      before[i] = composite.at(i).getFrameRect();
    }
    composite.move(sharov::point_t{-TEST_TWO_POINT_ZERO, TEST_SEVEN_POINT_ZERO});
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{
            TEST_SIX_POINT_ZERO, TEST_EIGHT_POINT_ZERO, sharov::point_t{-TEST_TWO_POINT_ZERO, TEST_SEVEN_POINT_ZERO}},
        "move(point) puts the composite centre into the requested point");
    for (std::size_t i = 0; i < 3; ++i) {
      const sharov::rectangle_t actual = composite.at(i).getFrameRect();
      checkPoint(actual.pos,
          sharov::point_t{before[i].pos.x - TEST_TWELVE_POINT_ZERO, before[i].pos.y + TEST_TWELVE_POINT_ZERO},
          "move(point) shifts every shape by the same offset");
    }

    sharov::Shape &polymorphic = composite;
    polymorphic.move(1.0, 1.0);
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_EIGHT_POINT_ZERO, sharov::point_t{-1.0, TEST_EIGHT_POINT_ZERO}},
        "move(dx, dy) works through the Shape interface");
  }

  void testScale()
  {
    sharov::CompositeShape composite = makeRectangleAndCircle();
    const double area = 8.0 + sharov::PI;
    const sharov::rectangle_t frame = composite.getFrameRect();

    composite.scale(TEST_TWO_POINT_ZERO);
    checkClose(composite.getArea(), TEST_FOUR_POINT_ZERO * area, "scale(k) multiplies the area by k * k");
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{TEST_TWELVE_POINT_ZERO, TEST_TEN_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "scale(k) multiplies the frame rect dimensions by k");

    composite.scale(TEST_ZERO_POINT_FIVE);
    checkClose(composite.getArea(), area, "scale(1 / k) restores the area");
    checkFrameRect(composite.getFrameRect(), frame, "scale(1 / k) restores the frame rect");

    sharov::Shape &polymorphic = composite;
    polymorphic.scale(TEST_THREE_POINT_ZERO);
    checkClose(composite.getArea(), TEST_NINE_POINT_ZERO * area, "scale(k) works through the Shape interface");
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{
            TEST_EIGHTEEN_POINT_ZERO, TEST_FIFTEEN_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "scaling through the Shape interface keeps the centre");
  }

  void testScaleIsIsotropicAboutTheFrameCenter()
  {
    sharov::CompositeShape composite = makeThreeShapes();
    const sharov::point_t center = composite.getFrameRect().pos;
    checkPoint(center, sharov::point_t{0.0, 0.0}, "the frame centre of the sample composite is the origin");

    sharov::rectangle_t before[3];
    for (std::size_t i = 0; i < 3; ++i) {
      before[i] = composite.at(i).getFrameRect();
    }

    const double coefficient = 3.0;
    composite.scale(coefficient);
    for (std::size_t i = 0; i < 3; ++i) {
      const sharov::rectangle_t actual = composite.at(i).getFrameRect();
      const sharov::point_t expectedCenter{
          center.x + (before[i].pos.x - center.x) * coefficient, center.y + (before[i].pos.y - center.y) * coefficient};
      checkPoint(actual.pos, expectedCenter, "every shape centre moves along the homothety");
      checkClose(actual.width, before[i].width * coefficient, "every shape width is scaled by k");
      checkClose(actual.height, before[i].height * coefficient, "every shape height is scaled by k");
    }
    checkFrameRect(composite.getFrameRect(),
        sharov::rectangle_t{TEST_EIGHTEEN_POINT_ZERO, TEST_TWENTY_FOUR_POINT_ZERO, sharov::point_t{0.0, 0.0}},
        "the composite frame rect is scaled about its own centre");
  }

  void testScaleRejectsNonPositiveCoefficients()
  {
    sharov::CompositeShape composite = makeRectangleAndCircle();
    const sharov::rectangle_t frame = composite.getFrameRect();
    const double area = composite.getArea();

    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.scale(0.0);
        },
        "scale(0) throws std::invalid_argument");
    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.scale(-TEST_TWO_POINT_ZERO);
        },
        "scale(negative) throws std::invalid_argument");
    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.scale(std::nan(""));
        },
        "scale(NaN) throws std::invalid_argument");

    checkFrameRect(composite.getFrameRect(), frame, "a rejected scale() leaves the frame rect intact");
    checkClose(composite.getArea(), area, "a rejected scale() leaves the area intact");
    checkSize(composite.size(), 2, "a rejected scale() leaves the shapes in place");
  }

  void testScaleOfEmptyComposite()
  {
    sharov::CompositeShape composite;
    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.scale(0.0);
        },
        "scale() validates the coefficient even for an empty composite");
    composite.scale(TEST_FOUR_POINT_ZERO);
    checkTrue(composite.empty(), "scaling an empty composite is a no-op");
    composite.move(1.0, TEST_TWO_POINT_ZERO);
    composite.move(sharov::point_t{TEST_FIVE_POINT_ZERO, TEST_SIX_POINT_ZERO});
    checkTrue(composite.empty(), "moving an empty composite is a no-op");
    checkClose(composite.getArea(), 0.0, "the area of an empty composite stays zero");
  }

  void testCloneKeepsTheDynamicType()
  {
    sharov::CompositeShape composite = makeRectangleAndCircle();
    sharov::Shape *const clone = composite.clone();

    checkTrue(clone != nullptr, "clone() returns a new object");
    checkTrue(dynamic_cast< sharov::CompositeShape * >(clone) != nullptr, "clone() of a composite returns a composite");
    checkTrue(dynamic_cast< sharov::Rectangle * >(clone) == nullptr, "clone() does not return a part of the composite");
    checkClose(clone->getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "the clone has the same area");
    checkFrameRect(clone->getFrameRect(), composite.getFrameRect(), "the clone has the same frame rect");

    sharov::CompositeShape *const compositeClone = dynamic_cast< sharov::CompositeShape * >(clone);
    checkSize(compositeClone->size(), 2, "the clone owns the same number of shapes");
    checkTrue(&compositeClone->at(0) != &composite.at(0), "the clone owns its own shapes");

    clone->scale(TEST_TWO_POINT_ZERO);
    checkClose(composite.getArea(), TEST_EIGHT_POINT_ZERO + sharov::PI, "scaling the clone leaves the original intact");
    delete clone;
  }

  void testCloneOfEveryShape()
  {
    sharov::Shape const *const shapes[] = {new sharov::Rectangle(4.0, 2.0, sharov::point_t{-1.0, 0.0}),
        new sharov::Square(2.0, sharov::point_t{0.0, -3.0}), new sharov::Diamond(5.0, 3.0, sharov::point_t{4.0, 5.0}),
        new sharov::Circle(1.0, sharov::point_t{2.0, 3.0}), new sharov::Ring(3.0, 1.5, sharov::point_t{-3.0, -4.0}),
        new sharov::Ellipse(4.0, 2.0, sharov::point_t{6.0, -3.0}),
        new sharov::Triangle(sharov::point_t{0.0, 0.0}, sharov::point_t{4.0, 0.0}, sharov::point_t{0.0, 3.0})};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    for (std::size_t i = 0; i < count; ++i) {
      const sharov::rectangle_t frame = shapes[i]->getFrameRect();
      sharov::Shape *const copy = shapes[i]->clone();
      checkTrue(copy != shapes[i], "clone() returns a distinct object");
      checkClose(copy->getArea(), shapes[i]->getArea(), "clone() keeps the area");
      checkFrameRect(copy->getFrameRect(), frame, "clone() keeps the frame rect");
      copy->move(TEST_FIFTY_POINT_ZERO, TEST_FIFTY_POINT_ZERO);
      checkFrameRect(shapes[i]->getFrameRect(), frame, "moving the clone leaves the original intact");
      delete copy;
      delete shapes[i];
    }
  }

  void testDestructorReleasesOwnedShapes()
  {
    g_destroyed_count = 0;
    {
      sharov::CompositeShape composite;
      composite.append(new ProbeShape(1.0, 1));
      composite.append(new ProbeShape(TEST_TWO_POINT_ZERO, 2));
      checkTrue(g_destroyed_count == 0, "the owned shapes stay alive while the composite is alive");
    }
    checkTrue(g_destroyed_count == 2, "the composite destructor releases every owned shape");

    g_destroyed_count = 0;
    sharov::CompositeShape *const heapComposite = new sharov::CompositeShape();
    heapComposite->append(new ProbeShape(1.0, 1));
    delete heapComposite;
    checkTrue(g_destroyed_count == 1, "deleting a composite releases its shapes");
  }

  void testReserveShrinkAndCapacity()
  {
    sharov::CompositeShape composite;
    checkSize(composite.capacity(), 0, "a new composite has no storage");
    composite.reserve(TEST_EIGHT);
    checkTrue(composite.capacity() >= TEST_EIGHT, "reserve() grows the capacity");
    checkSize(composite.size(), 0, "reserve() does not change the size");

    composite.append(new ProbeShape(1.0, 1));
    checkTrue(composite.capacity() >= TEST_EIGHT, "appending into the reserved storage does not reallocate");
    composite.reserve(2);
    checkTrue(composite.capacity() >= TEST_EIGHT, "reserve() never shrinks the capacity");

    composite.shrink();
    checkSize(composite.capacity(), 1, "shrink() reduces the capacity to the size");
    checkClose(composite.at(0).getArea(), 1.0, "shrink() keeps the shapes");

    composite.append(new ProbeShape(TEST_TWO_POINT_ZERO, 2));
    checkTrue(composite.capacity() >= composite.size(), "the capacity keeps up with the size");
    checkClose(composite.at(1).getArea(), TEST_TWO_POINT_ZERO, "appending after shrink() keeps the order");

    composite.clear();
    checkSize(composite.capacity(), 0, "clear() releases the storage");
    composite.shrink();
    checkSize(composite.capacity(), 0, "shrink() of an empty composite keeps no storage");
  }

  void testGrowthKeepsInsertionOrder()
  {
    sharov::CompositeShape composite;
    const int count = 64;
    for (int i = 0; i < count; ++i) {
      composite.append(new ProbeShape(static_cast< double >(i), i));
    }
    checkSize(composite.size(), static_cast< std::size_t >(count), "every appended shape is stored");
    checkTrue(composite.capacity() >= composite.size(), "the capacity keeps up with the size");

    bool ordered = true;
    for (std::size_t i = 0; i < composite.size(); ++i) {
      if (composite.at(i).getArea() != static_cast< double >(i)) {
        ordered = false;
      }
    }
    checkTrue(ordered, "the amortized growth keeps the insertion order");

    composite.shrink();
    checkSize(composite.capacity(), composite.size(), "shrink() fits the storage to the size");
    ordered = true;
    for (std::size_t i = 0; i < composite.size(); ++i) {
      if (composite.at(i).getArea() != static_cast< double >(i)) {
        ordered = false;
      }
    }
    checkTrue(ordered, "shrink() keeps the insertion order");
  }

  void testNullShapesAreRejected()
  {
    sharov::CompositeShape composite;
    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.append(nullptr);
        },
        "append(nullptr) throws std::invalid_argument");
    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.preappend(nullptr);
        },
        "preappend(nullptr) throws std::invalid_argument");
    checkThrows< std::invalid_argument >(
        [&composite]
        {
          composite.add(0, nullptr);
        },
        "add(0, nullptr) throws std::invalid_argument");
    checkTrue(composite.empty(), "rejected insertions do not change the composite");
  }

  void testConstOverloads()
  {
    sharov::CompositeShape composite = makeRectangleAndCircle();
    const sharov::CompositeShape &constant = composite;

    checkSize(constant.size(), 2, "size() is available on a const composite");
    checkTrue(!constant.empty(), "empty() is available on a const composite");
    checkClose(constant.first().getArea(), TEST_EIGHT_POINT_ZERO, "the const first() returns the first shape");
    checkClose(constant.last().getArea(), sharov::PI, "the const last() returns the last shape");
    checkClose(constant.at(1).getArea(), sharov::PI, "the const at() returns the requested shape");
    checkClose(constant.get(0).getArea(), TEST_EIGHT_POINT_ZERO, "the const get() returns the requested shape");
    checkTrue(&constant.at(0) == &composite.at(0), "the const at() refers to the stored shape");
    checkTrue(constant.capacity() >= constant.size(), "capacity() is available on a const composite");
    checkFrameRect(constant.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_FIVE_POINT_ZERO, sharov::point_t{0.0, TEST_ONE_POINT_FIVE}},
        "the const frame rect is correct");
  }

  void testCompositeInsideComposite()
  {
    sharov::CompositeShape inner;
    inner.append(new sharov::Square(TEST_TWO_POINT_ZERO, sharov::point_t{0.0, 0.0}));
    inner.append(new sharov::Circle(1.0, sharov::point_t{TEST_FOUR_POINT_ZERO, 0.0}));
    checkFrameRect(inner.getFrameRect(),
        sharov::rectangle_t{TEST_SIX_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{TEST_TWO_POINT_ZERO, 0.0}},
        "the inner composite frame rect is correct");

    const double innerArea = inner.getArea();
    sharov::CompositeShape outer;
    outer.append(inner.clone());
    outer.append(
        new sharov::Rectangle(TEST_TWO_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{-TEST_FOUR_POINT_ZERO, 0.0}));
    checkSize(outer.size(), 2, "a composite stores another composite as a shape");
    checkClose(outer.getArea(), innerArea + TEST_FOUR_POINT_ZERO, "the area includes the nested composite");
    checkFrameRect(outer.getFrameRect(),
        sharov::rectangle_t{TEST_TEN_POINT_ZERO, TEST_TWO_POINT_ZERO, sharov::point_t{0.0, 0.0}},
        "the outer frame rect encloses the nested composite");

    outer.scale(TEST_TWO_POINT_ZERO);
    checkClose(outer.getArea(), TEST_FOUR_POINT_ZERO * (innerArea + TEST_FOUR_POINT_ZERO),
        "scaling the outer composite scales the nested one");
    checkFrameRect(outer.getFrameRect(),
        sharov::rectangle_t{TEST_TWENTY_POINT_ZERO, TEST_FOUR_POINT_ZERO, sharov::point_t{0.0, 0.0}},
        "the outer frame rect is scaled about its centre");

    sharov::Shape *const polymorphic = outer.clone();
    checkTrue(dynamic_cast< sharov::CompositeShape * >(polymorphic) != nullptr,
        "a nested composite is still a composite under the Shape interface");
    delete polymorphic;
  }
}

int main()
{
  testDefaultConstruction();
  testAppendAndPreappend();
  testAddAtPosition();
  testAtAndGet();
  testRemove();
  testDropFirstAndDropLast();
  testClear();
  testCopyConstructor();
  testCopyAssignment();
  testMoveConstructor();
  testMoveAssignment();
  testEmptyAccessorsThrow();
  testArea();
  testFrameRect();
  testMoveShiftsAllShapes();
  testScale();
  testScaleIsIsotropicAboutTheFrameCenter();
  testScaleRejectsNonPositiveCoefficients();
  testScaleOfEmptyComposite();
  testCloneKeepsTheDynamicType();
  testCloneOfEveryShape();
  testDestructorReleasesOwnedShapes();
  testReserveShrinkAndCapacity();
  testGrowthKeepsInsertionOrder();
  testNullShapesAreRejected();
  testConstOverloads();
  testCompositeInsideComposite();

  std::cout << "checks: " << g_check_count << ", failures: " << g_failure_count << "\n";
  return g_failure_count == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
