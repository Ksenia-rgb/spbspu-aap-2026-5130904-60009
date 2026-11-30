#include "regular.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  const double PI = std::acos(-1.0);
}

safarbekov::Regular::Regular(const point_t & center, const point_t & vertex, size_t count):
  center_(center),
  vertex_(vertex),
  count_(count)
{
  if (count_ < 3)
  {
    throw std::invalid_argument("Regular: polygon must have at least 3 vertices");
  }
  if (getRadius() <= 0.0)
  {
    throw std::invalid_argument("Regular: vertex must not coincide with the center");
  }
}

double safarbekov::Regular::getRadius() const
{
  return std::hypot(vertex_.x - center_.x, vertex_.y - center_.y);
}

double safarbekov::Regular::getArea() const
{
  double r = getRadius();
  return count_ * r * r * std::sin(2.0 * PI / count_) / 2.0;
}

safarbekov::rectangle_t safarbekov::Regular::getFrameRect() const
{
  double r = getRadius();
  double start = std::atan2(vertex_.y - center_.y, vertex_.x - center_.x);
  double minX = vertex_.x;
  double maxX = vertex_.x;
  double minY = vertex_.y;
  double maxY = vertex_.y;
  for (size_t i = 1; i < count_; ++i)
  {
    double angle = start + 2.0 * PI * i / count_;
    double x = center_.x + r * std::cos(angle);
    double y = center_.y + r * std::sin(angle);
    minX = std::min(minX, x);
    maxX = std::max(maxX, x);
    minY = std::min(minY, y);
    maxY = std::max(maxY, y);
  }
  return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}

void safarbekov::Regular::move(const point_t & pos)
{
  move(pos.x - center_.x, pos.y - center_.y);
}

void safarbekov::Regular::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
  vertex_.x += dx;
  vertex_.y += dy;
}

void safarbekov::Regular::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Regular: scale factor must be positive");
  }
  vertex_.x = center_.x + (vertex_.x - center_.x) * k;
  vertex_.y = center_.y + (vertex_.y - center_.y) * k;
}
