#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <shape.hpp>

class CompositeShape final: public Shape
{
public:
  CompositeShape() noexcept = default;
  CompositeShape(const CompositeShape& other);
  CompositeShape(CompositeShape&& other) noexcept;
  CompositeShape& operator=(const CompositeShape& other);
  CompositeShape& operator=(CompositeShape&& other) noexcept;
  ~CompositeShape() override;

  CompositeShape* clone() const override;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t position) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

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

  bool remove(std::size_t index) noexcept;
  bool dropFirst() noexcept;
  bool dropLast() noexcept;
  void clear() noexcept;
  std::size_t size() const noexcept;
  bool empty() const noexcept;
  void reserve(std::size_t capacity);
  void shrink();
  std::size_t capacity() const noexcept;

private:
  Shape** shapes_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;

  void swap(CompositeShape& other) noexcept;
  void reallocate(std::size_t capacity);
  void checkIndex(std::size_t index) const;
};

#endif
