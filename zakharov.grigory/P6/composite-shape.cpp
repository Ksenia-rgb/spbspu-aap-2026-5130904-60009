#include "composite-shape.hpp"
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <shape-operations.hpp>

CompositeShape::CompositeShape(const CompositeShape& other)
{
  CompositeShape copy;
  copy.reserve(other.size());
  for (std::size_t i = 0; i < other.size(); ++i)
  {
    copy.append(other.get(i));
  }
  swap(copy);
}

CompositeShape::CompositeShape(CompositeShape&& other) noexcept
{
  swap(other);
}

CompositeShape& CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    CompositeShape moved(std::move(other));
    swap(moved);
  }
  return *this;
}

CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

void CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

CompositeShape* CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

double CompositeShape::getArea() const
{
  return totalArea(shapes_, size_);
}

rectangle_t CompositeShape::getFrameRect() const
{
  return boundingBox(shapes_, size_);
}

void CompositeShape::move(point_t position)
{
  const point_t center = getFrameRect().pos;
  move(position.x - center.x, position.y - center.y);
}

void CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void CompositeShape::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  scaleAll(shapes_, size_, getFrameRect().pos, factor);
}

void CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }
  std::unique_ptr< Shape > copy(shape.clone());
  if (size_ == capacity_)
  {
    if (capacity_ > std::numeric_limits< std::size_t >::max() / 2)
    {
      throw std::length_error("Too many shapes");
    }
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = copy.release();
  ++size_;
}

Shape& CompositeShape::first()
{
  return at(0);
}

const Shape& CompositeShape::first() const
{
  return at(0);
}

Shape& CompositeShape::last()
{
  return at(empty() ? 0 : size_ - 1);
}

const Shape& CompositeShape::last() const
{
  return at(empty() ? 0 : size_ - 1);
}

void CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index out of range");
  }
}

Shape& CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const Shape& CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

Shape& CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const Shape& CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

bool CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  shapes_[--size_] = nullptr;
  return true;
}

bool CompositeShape::dropFirst() noexcept
{
  return remove(0);
}

bool CompositeShape::dropLast() noexcept
{
  return !empty() && remove(size_ - 1);
}

void CompositeShape::clear() noexcept
{
  while (!empty())
  {
    dropLast();
  }
}

std::size_t CompositeShape::size() const noexcept
{
  return size_;
}

bool CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void CompositeShape::reallocate(std::size_t capacity)
{
  Shape** const data = capacity == 0 ? nullptr : new Shape*[capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    data[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = data;
  capacity_ = capacity;
}

void CompositeShape::reserve(std::size_t capacity)
{
  if (capacity > capacity_)
  {
    reallocate(capacity);
  }
}

void CompositeShape::shrink()
{
  if (size_ < capacity_)
  {
    reallocate(size_);
  }
}

std::size_t CompositeShape::capacity() const noexcept
{
  return capacity_;
}
