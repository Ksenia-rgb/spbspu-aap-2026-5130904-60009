#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace savkin
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() noexcept;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(std::size_t index, const Shape& shape);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;
    void remove(std::size_t index);
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool isEmpty() const noexcept;

  private:
    Shape** shapes_ = nullptr;
    std::size_t size_ = 0;

    void swapWith(CompositeShape& other) noexcept;
    void checkIndex(std::size_t index) const;
    std::size_t getLastIndex() const;
    void erase(std::size_t index) noexcept;
  };
}

#endif
