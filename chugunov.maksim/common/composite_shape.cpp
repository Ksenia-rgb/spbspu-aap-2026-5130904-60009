#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "shape-utils.hpp"

namespace chugunov {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(other.size_ == 0 ? nullptr : new Shape *[other.size_]),
    size_(0)
  {
    try {
      for (; size_ < other.size_; ++size_) {
        shapes_[size_] = other.shapes_[size_]->clone();
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    CompositeShape temp(std::move(other));
    swap(temp);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(size_t index, const Shape &shape)
  {
    if (index > size_) {
      throw std::out_of_range("index out of range");
    }
    Shape **const data = new Shape *[size_ + 1];
    Shape *copy = nullptr;
    try {
      copy = shape.clone();
    } catch (...) {
      delete[] data;
      throw;
    }
    for (size_t i = 0; i < index; ++i) {
      data[i] = shapes_[i];
    }
    data[index] = copy;
    for (size_t i = index; i < size_; ++i) {
      data[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = data;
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

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("index out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("index out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("index out of range");
    }
    delete shapes_[index];
    for (size_t i = index + 1; i < size_; ++i) {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (size_t i = 0; i < size_; ++i) {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty()) {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t result = shapes_[0]->getFrameRect();
    for (size_t i = 1; i < size_; ++i) {
      result = unite(result, shapes_[i]->getFrameRect());
    }
    return result;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
