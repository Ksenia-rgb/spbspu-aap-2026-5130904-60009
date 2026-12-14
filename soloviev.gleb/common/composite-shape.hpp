#ifndef SOLOVIEV_COMPOSITE_SHAPE_HPP
#define SOLOVIEV_COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <iosfwd>
#include <shape.hpp>

namespace soloviev {
  class CompositeShape {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    ~CompositeShape();
    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(std::size_t i, const Shape &shape);
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(std::size_t i);
    const Shape &at(std::size_t i) const;
    Shape &get(std::size_t i);
    const Shape &get(std::size_t i) const;
    bool remove(std::size_t i) noexcept;
    bool dropFirst() noexcept;
    bool dropLast() noexcept;
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void scale(const point_t &pos, double k);
    void print(std::ostream &out) const;
  private:
    Shape **shapes_;
    std::size_t n_;
  };
}

#endif
