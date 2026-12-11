#include "composite-shape.hpp"
#include <stdexcept>

berezin::CompositeShape::CompositeShape(const CompositeShape& other)
{
  if (!other.empty())
  {
    CompositeShape copies;
    copies.shapes_ = new Shape*[other.size_]();
    copies.size_ = other.size_;
    for (std::size_t i = 0; i < other.size_; i++)
    {
      copies.shapes_[i] = other.get(i).clone();
    }
    swapWith(copies);
  }
}

berezin::CompositeShape::CompositeShape(CompositeShape&& other) noexcept
{
  swapWith(other);
}

berezin::CompositeShape::~CompositeShape() noexcept
{
  clear();
}

berezin::CompositeShape& berezin::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swapWith(copy);
  }
  return *this;
}

berezin::CompositeShape& berezin::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swapWith(other);
  }
  return *this;
}

void berezin::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void berezin::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void berezin::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("insertion index out of range");
  }
  CompositeShape expanded;
  expanded.shapes_ = new Shape*[size_ + 1]();
  expanded.size_ = size_ + 1;
  expanded.shapes_[index] = shape.clone();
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

berezin::Shape& berezin::CompositeShape::first()
{
  return at(0);
}

const berezin::Shape& berezin::CompositeShape::first() const
{
  return at(0);
}

berezin::Shape& berezin::CompositeShape::last()
{
  return get(getLastIndex());
}

const berezin::Shape& berezin::CompositeShape::last() const
{
  return get(getLastIndex());
}

berezin::Shape& berezin::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const berezin::Shape& berezin::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

berezin::Shape& berezin::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const berezin::Shape& berezin::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void berezin::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  erase(index);
}

void berezin::CompositeShape::dropFirst() noexcept
{
  if (!empty())
  {
    erase(0);
  }
}

void berezin::CompositeShape::dropLast() noexcept
{
  if (!empty())
  {
    erase(size_ - 1);
  }
}

void berezin::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; i++)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t berezin::CompositeShape::size() const noexcept
{
  return size_;
}

bool berezin::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void berezin::CompositeShape::swapWith(CompositeShape& other) noexcept
{
  Shape** const saved_shapes = shapes_;
  const std::size_t saved_size = size_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  other.shapes_ = saved_shapes;
  other.size_ = saved_size;
}

void berezin::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("shape index out of range");
  }
}

std::size_t berezin::CompositeShape::getLastIndex() const
{
  checkIndex(0);
  return size_ - 1;
}

void berezin::CompositeShape::erase(std::size_t index) noexcept
{
  delete shapes_[index];
  size_--;
  for (std::size_t i = index; i < size_; i++)
  {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_] = nullptr;
  if (empty())
  {
    clear();
  }
}
