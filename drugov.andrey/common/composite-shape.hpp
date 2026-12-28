#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace drugov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &rhs);
    CompositeShape(CompositeShape &&rhs) noexcept;
    CompositeShape &operator=(const CompositeShape &rhs);
    CompositeShape &operator=(CompositeShape &&rhs) noexcept;
    ~CompositeShape();

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(const Shape &shape, std::size_t pos);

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

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const;

  private:
    Shape **shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void swap(CompositeShape &other) noexcept;
  };
}

#endif
