#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace chugunov {
  class CompositeShape {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    ~CompositeShape();

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(size_t index, const Shape &shape);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(size_t index);
    const Shape &at(size_t index) const;
    Shape &get(size_t index);
    const Shape &get(size_t index) const;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    size_t size() const;
    bool empty() const;

    double getArea() const;
    rectangle_t getFrameRect() const;

  private:
    Shape **shapes_;
    size_t size_;

    void swap(CompositeShape &other) noexcept;
  };
}

#endif
