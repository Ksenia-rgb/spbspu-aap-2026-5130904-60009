#ifndef COMP_SHAPE_HPP
#define COMP_SHAPE_HPP

#include <cstddef>

#include "shape.hpp"

namespace stamboliyski
{
  class CompositeShape
  {
  private:
    Shape **shapes_ = nullptr;
    size_t size_ = 0;

    void compShapeDeleter() noexcept;
    void swapper(CompositeShape &swap) noexcept;

  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape &comp_shape);
    CompositeShape(CompositeShape &&comp_shape) noexcept;
    ~CompositeShape() noexcept;
    CompositeShape &operator=(const CompositeShape &comp_shape);
    CompositeShape &operator=(CompositeShape &&comp_shape) noexcept;

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(size_t index, const Shape &shape);
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(size_t index);
    const Shape &at(size_t index) const;
    Shape &get(size_t index) noexcept;
    const Shape &get(size_t index) const noexcept;
    void remove(size_t index);
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;
    void reserve(size_t extra_size);

    Shape **shapes() const noexcept;
  };
}

#endif
