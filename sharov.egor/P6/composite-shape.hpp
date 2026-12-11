#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace sharov {
  class CompositeShape: public Shape {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape() override;

    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;

    void preappend(Shape *shape);
    void append(Shape *shape);
    void add(std::size_t index, Shape *shape);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;

    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const;
    bool empty() const;
    std::size_t capacity() const;
    void reserve(std::size_t capacity);
    void shrink();

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &position) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape *clone() const override;

  private:
    void swap(CompositeShape &other) noexcept;
    void ensureCapacity(std::size_t required);
    void insertAt(std::size_t index, Shape *shape);
    Shape *removeAt(std::size_t index);

    Shape **shapes_;
    std::size_t size_;
    std::size_t capacity_;
  };
}

#endif
