#include "composite-shape.hpp"

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace drugov
{
  namespace
  {
    const std::size_t initial_capacity = 4;
    const std::size_t growth_factor = 2;
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &rhs):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    reserve(rhs.size_);
    for (std::size_t i = 0; i < rhs.size_; ++i)
    {
      shapes_[i] = rhs.shapes_[i]->clone();
      ++size_;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&rhs) noexcept:
    shapes_(rhs.shapes_),
    size_(rhs.size_),
    capacity_(rhs.capacity_)
  {
    rhs.shapes_ = nullptr;
    rhs.size_ = 0;
    rhs.capacity_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &rhs)
  {
    CompositeShape copy(rhs);
    swap(copy);
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&rhs) noexcept
  {
    CompositeShape tmp(std::move(rhs));
    swap(tmp);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape &shape, std::size_t pos)
  {
    if (pos > size_)
    {
      throw std::out_of_range("CompositeShape::add: position out of range");
    }
    if (size_ == capacity_)
    {
      reserve(capacity_ == 0 ? initial_capacity : capacity_ * growth_factor);
    }
    Shape *const copy = shape.clone();
    for (std::size_t i = size_; i > pos; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[pos] = copy;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      return;
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape **const new_shapes = new Shape *[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    Shape **const new_shapes = size_ == 0 ? nullptr : new Shape *[size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const
  {
    return capacity_;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
}
