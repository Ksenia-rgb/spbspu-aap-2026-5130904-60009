#include "rectangle.hpp"
#include "../validation.hpp"
#include <ostream>

namespace anokhin
{
  Rectangle::Rectangle(const point_t & center, double width, double height):
    rect_{width, height, center}
  {
    requirePoint(center, "Rectangle: center must be finite");
    requirePositive(width, "Rectangle: width must be positive");
    requirePositive(height, "Rectangle: height must be positive");
    requireFinite(width * height, "Rectangle: area is too large");
  }

  Rectangle::Rectangle(const point_t & bottomLeft, const point_t & topRight):
    Rectangle(
      point_t{bottomLeft.x + (topRight.x - bottomLeft.x) / 2.0,
        bottomLeft.y + (topRight.y - bottomLeft.y) / 2.0},
      topRight.x - bottomLeft.x,
      topRight.y - bottomLeft.y)
  {}

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(const point_t & p)
  {
    requirePoint(p, "Rectangle: new position must be finite");
    rect_.pos = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    requireFinite(dx, "Rectangle: shift must be finite");
    requireFinite(dy, "Rectangle: shift must be finite");
    point_t next{rect_.pos.x + dx, rect_.pos.y + dy};
    requirePoint(next, "Rectangle: new position must be finite");
    rect_.pos = next;
  }

  void Rectangle::scale(double k)
  {
    requirePositive(k, "Rectangle: scale factor must be positive");
    double width = rect_.width * k;
    double height = rect_.height * k;
    requirePositive(width, "Rectangle: scaled width is out of range");
    requirePositive(height, "Rectangle: scaled height is out of range");
    requireFinite(width * height, "Rectangle: scaled area is too large");
    rect_.width = width;
    rect_.height = height;
  }

  std::ostream & Rectangle::serialize(std::ostream & os) const noexcept
  {
    os << "Rectangle: w=" << rect_.width << ", h=" << rect_.height 
       << ", x=" << rect_.pos.x << ", y=" << rect_.pos.y;
    return os;
  }
}
