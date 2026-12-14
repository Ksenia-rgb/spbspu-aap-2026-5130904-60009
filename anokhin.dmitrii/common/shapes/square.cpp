#include "square.hpp"
#include "../validation.hpp"
#include <ostream>

namespace anokhin
{
  Square::Square(const point_t & center, double side):
    center_{center},
    side_(side)
  {
    requirePoint(center, "Square: center must be finite");
    requirePositive(side, "Square: side must be positive");
    requireFinite(side * side, "Square: area is too large");
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return rectangle_t{side_, side_, center_};
  }

  void Square::move(const point_t & p)
  {
    requirePoint(p, "Square: new position must be finite");
    center_ = p;
  }

  void Square::move(double dx, double dy)
  {
    requireFinite(dx, "Square: shift must be finite");
    requireFinite(dy, "Square: shift must be finite");
    point_t next{center_.x + dx, center_.y + dy};
    requirePoint(next, "Square: new position must be finite");
    center_ = next;
  }

  void Square::scale(double k)
  {
    requirePositive(k, "Square: scale factor must be positive");
    double side = side_ * k;
    requirePositive(side, "Square: scaled side is out of range");
    requireFinite(side * side, "Square: scaled area is too large");
    side_ = side;
  }

  std::ostream & Square::serialize(std::ostream & os) const noexcept
  {
    os << "Square: side=" << side_ << ", x=" << center_.x << ", y=" << center_.y;
    return os;
  }
}
