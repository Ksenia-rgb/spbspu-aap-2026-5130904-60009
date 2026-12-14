#include "circle.hpp"

#include <stdexcept>

namespace aristov
{
  namespace
  {
    constexpr double two = 2.0;
  }

  Circle::Circle(double radius, const point_t& position):
    radius_(radius),
    position_(position)
  {
    if (radius <= 0.0)
    {
      throw std::invalid_argument("Radius must be positive");
    }
  }

  double Circle::getArea() const
  {
    const double PI = 3.14159265358979323846;
    return PI * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {two * radius_, two * radius_, position_};
  }

  void Circle::move(const point_t& point)
  {
    position_ = point;
  }

  void Circle::move(double dx, double dy)
  {
    position_.x += dx;
    position_.y += dy;
  }

  void Circle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    radius_ *= coefficient;
  }
}

aristov::Shape* aristov::Circle::clone() const
{
  return new Circle(radius_, position_);
}
