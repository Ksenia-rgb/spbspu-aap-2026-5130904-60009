#include "composite_shape.hpp"
#include <stdexcept>

savkin::CompositeShape::CompositeShape(const CompositeShape& other)
{
  if (!other.isEmpty())
  {
    CompositeShape copies;
    copies.shapes_ = new Shape*[other.size_]();
    copies.size_ = other.size_;
    for (std::size_t i = 0; i < other.size_; i++)
    {
      copies.shapes_[i] = other.get(i).duplicate();
    }
    swapWith(copies);
  }
}

savkin::CompositeShape::CompositeShape(CompositeShape&& other) noexcept
{
  swapWith(other);
}

savkin::CompositeShape::~CompositeShape() noexcept
{
  clear();
}

savkin::CompositeShape& savkin::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swapWith(copy);
  }
  return *this;
}

savkin::CompositeShape& savkin::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swapWith(other);
  }
  return *this;
}

void savkin::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void savkin::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void savkin::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("insertion index out of range");
  }
  CompositeShape expanded;
  expanded.shapes_ = new Shape*[size_ + 1]();
  expanded.size_ = size_ + 1;
  expanded.shapes_[index] = shape.duplicate();
  for (std::size_t i = 0; i < index; i++)
  {
    expanded.shapes_[i] = shapes_[i];
    shapes_[i] = nullptr;
  }
  for (std::size_t i = index; i < size_; i++)
  {
    expanded.shapes_[i + 1] = shapes_[i];
    shapes_[i] = nullptr;
  }
  swapWith(expanded);
}

savkin::Shape& savkin::CompositeShape::first()
{
  return at(0);
}

const savkin::Shape& savkin::CompositeShape::first() const
{
  return at(0);
}

savkin::Shape& savkin::CompositeShape::last()
{
  return get(getLastIndex());
}

const savkin::Shape& savkin::CompositeShape::last() const
{
  return get(getLastIndex());
}

savkin::Shape& savkin::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const savkin::Shape& savkin::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

savkin::Shape& savkin::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const savkin::Shape& savkin::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void savkin::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  erase(index);
}

void savkin::CompositeShape::dropFirst() noexcept
{
  if (!isEmpty())
  {
    erase(0);
  }
}

void savkin::CompositeShape::dropLast() noexcept
{
  if (!isEmpty())
  {
    erase(size_ - 1);
  }
}

void savkin::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; i++)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t savkin::CompositeShape::size() const noexcept
{
  return size_;
}

bool savkin::CompositeShape::isEmpty() const noexcept
{
  return size_ == 0;
}

void savkin::CompositeShape::swapWith(CompositeShape& other) noexcept
{
  Shape** const saved_shapes = shapes_;
  const std::size_t saved_size = size_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  other.shapes_ = saved_shapes;
  other.size_ = saved_size;
}

void savkin::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("shape index out of range");
  }
}

std::size_t savkin::CompositeShape::getLastIndex() const
{
  checkIndex(0);
  return size_ - 1;
}

void savkin::CompositeShape::erase(std::size_t index) noexcept
{
  delete shapes_[index];
  size_--;
  for (std::size_t i = index; i < size_; i++)
  {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_] = nullptr;
  if (isEmpty())
  {
    clear();
  }
}
