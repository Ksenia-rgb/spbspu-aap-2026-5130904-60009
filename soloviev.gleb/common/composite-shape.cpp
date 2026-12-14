#include <composite-shape.hpp>
#include <limits>
#include <stdexcept>
#include <shape-utils.hpp>

soloviev::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  n_(0)
{}

soloviev::CompositeShape::CompositeShape(const CompositeShape &other):
  CompositeShape()
{
  if (!other.empty()) {
    shapes_ = new Shape *[other.n_];
    try {
      for (; n_ < other.n_; ++n_) {
        shapes_[n_] = other.shapes_[n_]->clone();
      }
    } catch (...) {
      clear();
      throw;
    }
  }
}

soloviev::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  n_(other.n_)
{
  other.shapes_ = nullptr;
  other.n_ = 0;
}

soloviev::CompositeShape &soloviev::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other) {
    CompositeShape tmp(other);
    *this = static_cast< CompositeShape && >(tmp);
  }
  return *this;
}

soloviev::CompositeShape &soloviev::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other) {
    clear();
    shapes_ = other.shapes_;
    n_ = other.n_;
    other.shapes_ = nullptr;
    other.n_ = 0;
  }
  return *this;
}

soloviev::CompositeShape::~CompositeShape()
{
  clear();
}

void soloviev::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void soloviev::CompositeShape::append(const Shape &shape)
{
  add(n_, shape);
}

void soloviev::CompositeShape::add(std::size_t i, const Shape &shape)
{
  if (i > n_) {
    throw std::out_of_range("Invalid index");
  }
  if (n_ == std::numeric_limits< std::size_t >::max()) {
    throw std::length_error("Too many shapes");
  }
  Shape **next = new Shape *[n_ + 1];
  try {
    next[i] = shape.clone();
  } catch (...) {
    delete[] next;
    throw;
  }
  for (std::size_t j = 0; j < i; ++j) {
    next[j] = shapes_[j];
  }
  for (std::size_t j = i; j < n_; ++j) {
    next[j + 1] = shapes_[j];
  }
  delete[] shapes_;
  shapes_ = next;
  ++n_;
}

soloviev::Shape &soloviev::CompositeShape::first()
{
  return at(0);
}

const soloviev::Shape &soloviev::CompositeShape::first() const
{
  return at(0);
}

soloviev::Shape &soloviev::CompositeShape::last()
{
  return at(empty() ? 0 : n_ - 1);
}

const soloviev::Shape &soloviev::CompositeShape::last() const
{
  return at(empty() ? 0 : n_ - 1);
}

soloviev::Shape &soloviev::CompositeShape::at(std::size_t i)
{
  if (i >= n_) {
    throw std::out_of_range("Invalid index");
  }
  return get(i);
}

const soloviev::Shape &soloviev::CompositeShape::at(std::size_t i) const
{
  if (i >= n_) {
    throw std::out_of_range("Invalid index");
  }
  return get(i);
}

soloviev::Shape &soloviev::CompositeShape::get(std::size_t i)
{
  return *shapes_[i];
}

const soloviev::Shape &soloviev::CompositeShape::get(std::size_t i) const
{
  return *shapes_[i];
}

bool soloviev::CompositeShape::remove(std::size_t i) noexcept
{
  if (i >= n_) {
    return false;
  }
  delete shapes_[i];
  for (std::size_t j = i + 1; j < n_; ++j) {
    shapes_[j - 1] = shapes_[j];
  }
  --n_;
  if (n_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
  }
  return true;
}

bool soloviev::CompositeShape::dropFirst() noexcept
{
  return remove(0);
}

bool soloviev::CompositeShape::dropLast() noexcept
{
  return !empty() && remove(n_ - 1);
}

void soloviev::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < n_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  n_ = 0;
}

std::size_t soloviev::CompositeShape::size() const noexcept
{
  return n_;
}

bool soloviev::CompositeShape::empty() const noexcept
{
  return n_ == 0;
}

void soloviev::CompositeShape::scale(const point_t &pos, double k)
{
  scaleAll(shapes_, n_, pos, k);
}

void soloviev::CompositeShape::print(std::ostream &out) const
{
  printShapes(out, shapes_, n_);
}
