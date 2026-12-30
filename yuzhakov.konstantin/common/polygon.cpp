#include "polygon.hpp"
#include <cmath>
#include <stdexcept>
#include "geometry.hpp"

yuzhakov::Polygon::Polygon(const Polygon& other):
  Polygon(other.points_, other.size_)
{}

yuzhakov::Polygon::Polygon(Polygon&& other) noexcept:
  points_(other.points_),
  size_(other.size_)
{
  other.points_ = nullptr;
  other.size_ = 0;
}

yuzhakov::Polygon::Polygon(const point_t* points, const size_t count):
  points_(nullptr),
  size_(count)
{
  const size_t minSize = 3;
  if ((points == nullptr) || (count < minSize))
  {
    throw std::invalid_argument("Polygon: need 3 or more points");
  }
  points_ = new point_t[count];
  for (size_t i = 0; i < count; ++i)
  {
    points_[i] = points[i];
  }
  if (getSignedArea() == 0.0)
  {
    delete[] points_;
    throw std::invalid_argument("Polygon: zero area");
  }
}

yuzhakov::Polygon::~Polygon()
{
  delete[] points_;
}

yuzhakov::Polygon& yuzhakov::Polygon::operator=(const Polygon& other)
{
  if (this != &other)
  {
    Polygon copy(other);
    swap(copy);
  }
  return *this;
}

yuzhakov::Polygon& yuzhakov::Polygon::operator=(Polygon&& other) noexcept
{
  if (this != &other)
  {
    delete[] points_;
    points_ = other.points_;
    size_ = other.size_;
    other.points_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

double yuzhakov::Polygon::getArea() const
{
  return std::abs(getSignedArea());
}

yuzhakov::rectangle_t yuzhakov::Polygon::getFrameRect() const
{
  return getFrame(points_, size_);
}

void yuzhakov::Polygon::move(const point_t& point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void yuzhakov::Polygon::move(const double dx, const double dy)
{
  for (size_t i = 0; i < size_; ++i)
  {
    points_[i] = shift(points_[i], dx, dy);
  }
}

void yuzhakov::Polygon::scale(const double ratio)
{
  checkRatio(ratio);
  const point_t center = getCenter();
  for (size_t i = 0; i < size_; ++i)
  {
    points_[i] = scalePoint(points_[i], center, ratio);
  }
}

yuzhakov::Shape* yuzhakov::Polygon::clone() const
{
  return new Polygon(*this);
}

double yuzhakov::Polygon::getSignedArea() const
{
  const double half = 0.5;
  double sum = 0.0;
  for (size_t i = 0; i < size_; ++i)
  {
    const point_t& current = points_[i];
    const point_t& next = points_[(i + 1) % size_];
    sum += (current.x * next.y) - (next.x * current.y);
  }
  return sum * half;
}

yuzhakov::point_t yuzhakov::Polygon::getCenter() const
{
  const double centroidFactor = 6.0;
  const point_t& origin = points_[0];
  point_t sum{0.0, 0.0};
  for (size_t i = 0; i < size_; ++i)
  {
    const point_t& current = points_[i];
    const point_t& next = points_[(i + 1) % size_];
    const double product = cross(origin, current, next);
    sum.x += ((current.x - origin.x) + (next.x - origin.x)) * product;
    sum.y += ((current.y - origin.y) + (next.y - origin.y)) * product;
  }
  const double divisor = centroidFactor * getSignedArea();
  return point_t{origin.x + (sum.x / divisor), origin.y + (sum.y / divisor)};
}

void yuzhakov::Polygon::swap(Polygon& other) noexcept
{
  point_t* const ownPoints = points_;
  points_ = other.points_;
  other.points_ = ownPoints;
  const size_t ownSize = size_;
  size_ = other.size_;
  other.size_ = ownSize;
}
