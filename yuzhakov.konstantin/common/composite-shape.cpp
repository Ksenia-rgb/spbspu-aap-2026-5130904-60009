#include "composite-shape.hpp"
#include <stdexcept>

yuzhakov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

yuzhakov::CompositeShape::CompositeShape(const CompositeShape& other):
  CompositeShape()
{
  if (other.empty())
  {
    return;
  }
  shapes_ = new Shape*[other.size_];
  for (; size_ < other.size_; ++size_)
  {
    shapes_[size_] = other.shapes_[size_]->clone();
  }
}

yuzhakov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  CompositeShape()
{
  swap(other);
}

yuzhakov::CompositeShape::~CompositeShape()
{
  clear();
}

yuzhakov::CompositeShape& yuzhakov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

yuzhakov::CompositeShape& yuzhakov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void yuzhakov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void yuzhakov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void yuzhakov::CompositeShape::add(const size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape: bad index");
  }
  Shape** const extendedShapes = new Shape*[size_ + 1];
  try
  {
    extendedShapes[index] = shape.clone();
  }
  catch (...)
  {
    delete[] extendedShapes;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    extendedShapes[i] = shapes_[i];
  }
  for (size_t i = index; i < size_; ++i)
  {
    extendedShapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = extendedShapes;
  ++size_;
}

yuzhakov::Shape& yuzhakov::CompositeShape::first()
{
  return at(0);
}

const yuzhakov::Shape& yuzhakov::CompositeShape::first() const
{
  return at(0);
}

yuzhakov::Shape& yuzhakov::CompositeShape::last()
{
  checkIndex(0);
  return get(size_ - 1);
}

const yuzhakov::Shape& yuzhakov::CompositeShape::last() const
{
  checkIndex(0);
  return get(size_ - 1);
}

yuzhakov::Shape& yuzhakov::CompositeShape::at(const size_t index)
{
  checkIndex(index);
  return get(index);
}

const yuzhakov::Shape& yuzhakov::CompositeShape::at(const size_t index) const
{
  checkIndex(index);
  return get(index);
}

yuzhakov::Shape& yuzhakov::CompositeShape::get(const size_t index) noexcept
{
  return *shapes_[index];
}

const yuzhakov::Shape& yuzhakov::CompositeShape::get(const size_t index) const noexcept
{
  return *shapes_[index];
}

void yuzhakov::CompositeShape::remove(const size_t index)
{
  checkIndex(index);
  delete shapes_[index];
  for (size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  shapes_[size_] = nullptr;
}

void yuzhakov::CompositeShape::dropFirst()
{
  remove(0);
}

void yuzhakov::CompositeShape::dropLast()
{
  checkIndex(0);
  remove(size_ - 1);
}

void yuzhakov::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t yuzhakov::CompositeShape::size() const noexcept
{
  return size_;
}

bool yuzhakov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void yuzhakov::CompositeShape::checkIndex(const size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: bad index");
  }
}

void yuzhakov::CompositeShape::swap(CompositeShape& other) noexcept
{
  Shape** const ownShapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = ownShapes;
  const size_t ownSize = size_;
  size_ = other.size_;
  other.size_ = ownSize;
}
