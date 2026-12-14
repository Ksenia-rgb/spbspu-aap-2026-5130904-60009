#include "composite-shape.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

aristov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

aristov::CompositeShape::~CompositeShape()
{
  clear();
}

aristov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  Shape** newShapes = new Shape*[other.size_];

  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      newShapes[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete newShapes[i];
    }

    delete[] newShapes;
    size_ = 0;
    throw;
  }

  shapes_ = newShapes;
}

aristov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

aristov::CompositeShape& aristov::CompositeShape::operator=(
  const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temporary(other);
    *this = std::move(temporary);
  }

  return *this;
}

aristov::CompositeShape& aristov::CompositeShape::operator=(
  CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();

    shapes_ = other.shapes_;
    size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  return *this;
}

void aristov::CompositeShape::append(const Shape& shape)
{
  Shape* newShape = shape.clone();
  Shape** newShapes = nullptr;

  try
  {
    newShapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete newShape;
    throw;
  }

  for (std::size_t i = 0; i < size_; ++i)
  {
    newShapes[i] = shapes_[i];
  }

  newShapes[size_] = newShape;

  delete[] shapes_;
  shapes_ = newShapes;
  ++size_;
}

void aristov::CompositeShape::preappend(const Shape& shape)
{
  Shape* newShape = shape.clone();
  Shape** newShapes = nullptr;

  try
  {
    newShapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete newShape;
    throw;
  }

  newShapes[0] = newShape;

  for (std::size_t i = 0; i < size_; ++i)
  {
    newShapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = newShapes;
  ++size_;
}

void aristov::CompositeShape::add(const Shape& shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape: invalid insertion index");
  }

  Shape* newShape = shape.clone();
  Shape** newShapes = nullptr;

  try
  {
    newShapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete newShape;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    newShapes[i] = shapes_[i];
  }

  newShapes[index] = newShape;

  for (std::size_t i = index; i < size_; ++i)
  {
    newShapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = newShapes;
  ++size_;
}

aristov::Shape& aristov::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: figure is empty");
  }

  return *shapes_[0];
}

const aristov::Shape& aristov::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: figure is empty");
  }

  return *shapes_[0];
}

aristov::Shape& aristov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: figure is empty");
  }

  return *shapes_[size_ - 1];
}

const aristov::Shape& aristov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape: figure is empty");
  }

  return *shapes_[size_ - 1];
}

aristov::Shape& aristov::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return *shapes_[index];
}

const aristov::Shape& aristov::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return *shapes_[index];
}

aristov::Shape& aristov::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const aristov::Shape& aristov::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void aristov::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);

  const std::size_t newSize = size_ - 1;
  Shape** newShapes = nullptr;

  if (newSize > 0)
  {
    newShapes = new Shape*[newSize];

    for (std::size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }

    for (std::size_t i = index + 1; i < size_; ++i)
    {
      newShapes[i - 1] = shapes_[i];
    }
  }

  delete shapes_[index];
  delete[] shapes_;

  shapes_ = newShapes;
  size_ = newSize;
}

void aristov::CompositeShape::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void aristov::CompositeShape::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void aristov::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }

  delete[] shapes_;

  shapes_ = nullptr;
  size_ = 0;
}

std::size_t aristov::CompositeShape::size() const noexcept
{
  return size_;
}

bool aristov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

double aristov::CompositeShape::getArea() const
{
  double area = 0.0;

  for (std::size_t i = 0; i < size_; ++i)
  {
    area += shapes_[i]->getArea();
  }

  return area;
}

aristov::rectangle_t aristov::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  const rectangle_t firstRect = shapes_[0]->getFrameRect();

  double left = firstRect.pos.x - firstRect.width / 2.0;
  double right = firstRect.pos.x + firstRect.width / 2.0;
  double bottom = firstRect.pos.y - firstRect.height / 2.0;
  double top = firstRect.pos.y + firstRect.height / 2.0;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t rect = shapes_[i]->getFrameRect();

    const double currentLeft = rect.pos.x - rect.width / 2.0;
    const double currentRight = rect.pos.x + rect.width / 2.0;
    const double currentBottom = rect.pos.y - rect.height / 2.0;
    const double currentTop = rect.pos.y + rect.height / 2.0;

    if (currentLeft < left)
    {
      left = currentLeft;
    }

    if (currentRight > right)
    {
      right = currentRight;
    }

    if (currentBottom < bottom)
    {
      bottom = currentBottom;
    }

    if (currentTop > top)
    {
      top = currentTop;
    }
  }

  return {
    right - left,
    top - bottom,
    {(left + right) / 2.0, (bottom + top) / 2.0}
  };
}

void aristov::CompositeShape::move(const point_t& point)
{
  if (empty())
  {
    return;
  }

  const rectangle_t frame = getFrameRect();

  move(point.x - frame.pos.x, point.y - frame.pos.y);
}

void aristov::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void aristov::CompositeShape::scale(double coefficient)
{
  if (!std::isfinite(coefficient) || coefficient <= 0.0)
  {
    throw std::invalid_argument("CompositeShape: invalid scale coefficient");
  }

  if (empty())
  {
    return;
  }

  const point_t center = getFrameRect().pos;

  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t oldPosition = shapes_[i]->getFrameRect().pos;

    const point_t newPosition = {
      center.x + (oldPosition.x - center.x) * coefficient,
      center.y + (oldPosition.y - center.y) * coefficient
    };

    shapes_[i]->scale(coefficient);
    shapes_[i]->move(newPosition);
  }
}

aristov::Shape* aristov::CompositeShape::clone() const
{
  CompositeShape* copy = new CompositeShape();
  for (std::size_t i = 0; i < size_; ++i)
  {
    copy->append(*shapes_[i]);
  }
  return copy;
}

void aristov::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: invalid index");
  }
}
