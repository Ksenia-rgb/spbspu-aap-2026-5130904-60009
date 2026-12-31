#include <composite-shape.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace zybtsev
{
  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    Shape** newShapes = new Shape*[other.size_];

    std::size_t copied = 0;

    try
    {
      for (; copied < other.size_; ++copied)
      {
        newShapes[copied] = other.shapes_[copied]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < copied; ++i)
      {
        delete newShapes[i];
      }

      delete[] newShapes;
      throw;
    }

    shapes_ = newShapes;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      std::swap(shapes_, copy.shapes_);
      std::swap(size_, copy.size_);
    }

    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();

      delete[] shapes_;

      shapes_ = other.shapes_;
      size_ = other.size_;

      other.shapes_ = nullptr;
      other.size_ = 0;
    }

    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::checkShape(Shape* shape) const
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape is null");
    }

    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i] == shape)
      {
        throw std::invalid_argument("Shape already exists");
      }
    }
  }

  void CompositeShape::add(Shape* shape)
  {
    append(shape);
  }

  void CompositeShape::append(Shape* shape)
  {
    checkShape(shape);

    Shape** newShapes = new Shape*[size_ + 1];

    for (std::size_t i = 0; i < size_; ++i)
    {
      newShapes[i] = shapes_[i];
    }

    newShapes[size_] = shape;

    delete[] shapes_;

    shapes_ = newShapes;
    ++size_;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    checkShape(shape);

    Shape** newShapes = new Shape*[size_ + 1];

    newShapes[0] = shape;

    for (std::size_t i = 0; i < size_; ++i)
    {
      newShapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;

    shapes_ = newShapes;
    ++size_;
  }

  Shape* CompositeShape::first()
  {
    return at(0);
  }

  const Shape* CompositeShape::first() const
  {
    return at(0);
  }

  Shape* CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return shapes_[size_ - 1];
  }

  const Shape* CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return shapes_[size_ - 1];
  }

  Shape* CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }

    return shapes_[index];
  }

  const Shape* CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }

    return shapes_[index];
  }

  Shape* CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape* CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }

    delete shapes_[index];

    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }

    --size_;
  }

  void CompositeShape::remove(Shape* shape)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i] == shape)
      {
        remove(i);
        return;
      }
    }

    throw std::invalid_argument("Shape not found");
  }

  void CompositeShape::dropFirst()
  {
    remove(static_cast< std::size_t >(0));
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }

    delete[] shapes_;

    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double area = 0.0;

    for (std::size_t i = 0; i < size_; ++i)
    {
      area += shapes_[i]->getArea();
    }

    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("CompositeShape is empty");
    }

    rectangle_t firstFrame = shapes_[0]->getFrameRect();

    double minX = firstFrame.pos.x - firstFrame.width / 2.0;
    double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
    double minY = firstFrame.pos.y - firstFrame.height / 2.0;
    double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t frame = shapes_[i]->getFrameRect();

      minX = std::min(minX, frame.pos.x - frame.width / 2.0);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
      minY = std::min(minY, frame.pos.y - frame.height / 2.0);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
    }

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void CompositeShape::move(point_t pos)
  {
    if (empty())
    {
      throw std::logic_error("CompositeShape is empty");
    }

    const rectangle_t frame = getFrameRect();

    move(pos.x - frame.pos.x, pos.y - frame.pos.y);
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
      throw std::invalid_argument("Invalid scale factor");
    }

    if (empty())
    {
      throw std::logic_error("CompositeShape is empty");
    }

    const rectangle_t frame = getFrameRect();

    for (std::size_t i = 0; i < size_; ++i)
    {
      const rectangle_t shapeFrame = shapes_[i]->getFrameRect();

      const double newX = frame.pos.x + (shapeFrame.pos.x - frame.pos.x) * factor;

      const double newY = frame.pos.y + (shapeFrame.pos.y - frame.pos.y) * factor;

      shapes_[i]->scale(factor);
      shapes_[i]->move({newX, newY});
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
}
