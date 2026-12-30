#include "comp_shape.hpp"

#include <stdexcept>

stamboliyski::CompositeShape::CompositeShape(const CompositeShape &comp_shape)
{
  size_ = comp_shape.size_;
  if (comp_shape.size_ != 0)
  {
    shapes_ = new Shape *[comp_shape.size_];
    for (size_t i = 0; i < comp_shape.size_; i++)
    {
      shapes_[i] = comp_shape.shapes_[i]->clone();
    }
  }
  else
  {
    shapes_ = nullptr;
  }
}
stamboliyski::CompositeShape::CompositeShape(CompositeShape &&comp_shape) noexcept
{
  size_ = comp_shape.size_;
  if (comp_shape.size_ != 0)
  {
    shapes_ = comp_shape.shapes_;
  }
  else
  {
    shapes_ = nullptr;
  }
  comp_shape.shapes_ = nullptr;
  comp_shape.size_ = 0;
}
stamboliyski::CompositeShape::~CompositeShape() noexcept
{
  compShapeDeleter();
}
stamboliyski::CompositeShape &stamboliyski::CompositeShape::operator=(const CompositeShape &comp_shape)
{
  if (this != &comp_shape)
  {
    CompositeShape temp(comp_shape);
    this->compShapeDeleter();
    swapper(temp);
  }
  return *this;
}
stamboliyski::CompositeShape &stamboliyski::CompositeShape::operator=(CompositeShape &&comp_shape) noexcept
{
  if (this != &comp_shape)
  {
    compShapeDeleter();
    swapper(comp_shape);
  }
  return *this;
}

void stamboliyski::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}
void stamboliyski::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}
void stamboliyski::CompositeShape::add(size_t index, const Shape &shape)
{
  if (index < 0 || index > size_)
  {
    throw std::invalid_argument("invalid index");
  }
  reserve(1);
  for (size_t i = size_; i > index; i--)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = shape.clone();
  size_++;
}
stamboliyski::Shape &stamboliyski::CompositeShape::first()
{
  return at(0);
}
const stamboliyski::Shape &stamboliyski::CompositeShape::first() const
{
  return at(0);
}
stamboliyski::Shape &stamboliyski::CompositeShape::last()
{
  return at(size_ - 1);
}
const stamboliyski::Shape &stamboliyski::CompositeShape::last() const
{
  return at(size_ - 1);
}
stamboliyski::Shape &stamboliyski::CompositeShape::at(size_t index)
{
  if (index < 0 || index > size_)
  {
    throw std::invalid_argument("invalid index");
  }
  return get(index);
}
const stamboliyski::Shape &stamboliyski::CompositeShape::at(size_t index) const
{
  if (index < 0 || index > size_)
  {
    throw std::invalid_argument("invalid index");
  }
  return get(index);
}
stamboliyski::Shape &stamboliyski::CompositeShape::get(std::size_t index) noexcept
{
  if (index >= 0 && index < size_)
  {
    return *shapes_[index];
  }
}
const stamboliyski::Shape &stamboliyski::CompositeShape::get(std::size_t index) const noexcept
{
  if (index >= 0 && index < size_)
  {
    return *shapes_[index];
  }
}
void stamboliyski::CompositeShape::remove(size_t index)
{
  size_t cycle_modifier = 0;
  Shape **temp_shapes = new Shape *[size_ - 1]();
  for (size_t i = 0; i < size_ - 1; i++)
  {
    if (index == i)
    {
      cycle_modifier++;
    }
    temp_shapes[i] = shapes_[i + cycle_modifier];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = temp_shapes;
  size_--;
}
void stamboliyski::CompositeShape::dropFirst() noexcept
{
  if (!empty())
  {
    remove(0);
  }
}
void stamboliyski::CompositeShape::dropLast() noexcept
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}
void stamboliyski::CompositeShape::clear() noexcept
{
  if (!empty())
  {
    size_t temp_size = size_;
    for (size_t i = 0; i < temp_size; i++)
    {
      dropFirst();
    }
  }
}
size_t stamboliyski::CompositeShape::size() const noexcept
{
  return size_;
}
bool stamboliyski::CompositeShape::empty() const noexcept
{
  if (size_ == 0)
  {
    return true;
  }
  else
  {
    return false;
  }
}

void stamboliyski::CompositeShape::reserve(size_t extra_size)
{
  Shape **temp_shapes = new Shape *[size_ + extra_size]();
  for (size_t i = 0; i < size_; i++)
  {
    temp_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = temp_shapes;
}

void stamboliyski::CompositeShape::compShapeDeleter() noexcept
{
  for (size_t i = 0; i < size_; i++)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}
void stamboliyski::CompositeShape::swapper(CompositeShape &swap) noexcept
{
  shapes_ = swap.shapes_;
  size_ = swap.size_;
  swap.shapes_ = nullptr;
  swap.size_ = 0;
}

stamboliyski::Shape **stamboliyski::CompositeShape::shapes() const noexcept
{
  return shapes_;
}
