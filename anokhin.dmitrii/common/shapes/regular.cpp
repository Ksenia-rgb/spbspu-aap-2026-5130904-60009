#include "regular.hpp"
#include "../validation.hpp"
#include <cmath>
#include <ostream>

namespace anokhin
{
  namespace
  {
    constexpr double pi = 3.14159265358979323846;
    constexpr double halfPi = pi / 2.0;
    constexpr double fullTurn = 2.0 * pi;
    constexpr double half = 0.5;
    constexpr std::size_t minVertexCount = 3;
    constexpr std::size_t maxVertexCount = 1000000;

    double calcArea(std::size_t count, double radius)
    {
      double n = static_cast< double >(count);
      return half * n * radius * radius * std::sin(fullTurn / n);
    }
  }

  Regular::Regular(const point_t & center, std::size_t count, double radius):
    Regular(center, count, radius, halfPi)
  {}

  Regular::Regular(const point_t & center, const point_t & vertex, std::size_t count):
    Regular(center, count,
      std::hypot(vertex.x - center.x, vertex.y - center.y),
      std::atan2(vertex.y - center.y, vertex.x - center.x))
  {}

  Regular::Regular(const point_t & center, std::size_t count, double radius, double angle):
    center_{center},
    count_(count),
    radius_(radius),
    angle_(angle)
  {
    requirePoint(center, "Regular: center must be finite");
    if (count < minVertexCount || count > maxVertexCount)
    {
      throw std::invalid_argument("Regular: vertex count must be from 3 to 1000000");
    }
    requirePositive(radius, "Regular: radius must be positive");
    requireFinite(angle, "Regular: vertex must differ from center and be finite");
    requireFinite(calcArea(count, radius), "Regular: area is too large");
  }

  double Regular::getArea() const
  {
    return calcArea(count_, radius_);
  }

  rectangle_t Regular::getFrameRect() const
  {
    double n = static_cast< double >(count_);
    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;
    for (std::size_t i = 0; i < count_; ++i)
    {
      double a = angle_ + fullTurn * static_cast< double >(i) / n;
      double x = center_.x + radius_ * std::cos(a);
      double y = center_.y + radius_ * std::sin(a);
      if (i == 0)
      {
        minX = maxX = x;
        minY = maxY = y;
      }
      else
      {
        minX = std::fmin(minX, x);
        maxX = std::fmax(maxX, x);
        minY = std::fmin(minY, y);
        maxY = std::fmax(maxY, y);
      }
    }
    return rectangle_t{maxX - minX, maxY - minY, point_t{(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void Regular::move(const point_t & p)
  {
    requirePoint(p, "Regular: new position must be finite");
    center_ = p;
  }

  void Regular::move(double dx, double dy)
  {
    requireFinite(dx, "Regular: shift must be finite");
    requireFinite(dy, "Regular: shift must be finite");
    point_t next{center_.x + dx, center_.y + dy};
    requirePoint(next, "Regular: new position must be finite");
    center_ = next;
  }

  void Regular::scale(double k)
  {
    requirePositive(k, "Regular: scale factor must be positive");
    double radius = radius_ * k;
    requirePositive(radius, "Regular: scaled radius is out of range");
    requireFinite(calcArea(count_, radius), "Regular: scaled area is too large");
    radius_ = radius;
  }

  std::ostream & Regular::serialize(std::ostream & os) const noexcept
  {
    os << "Regular: count=" << count_ << ", radius=" << radius_ 
       << ", x=" << center_.x << ", y=" << center_.y;
    return os;
  }
}
