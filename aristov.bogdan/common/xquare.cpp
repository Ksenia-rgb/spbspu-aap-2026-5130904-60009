#include "xquare.hpp"

#include <stdexcept>

namespace aristov
{
  namespace
  {
    constexpr double two = 2.0;
  }

  Xquare::Xquare(double diagonal, const point_t& position):
    diagonal_(diagonal),
    position_(position)
  {
    if (diagonal <= 0.0)
    {
      throw std::invalid_argument("Diagonal must be positive");
    }
  }

  double Xquare::getArea() const
  {
    return diagonal_ * diagonal_ / two;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    return {diagonal_, diagonal_, position_};
  }

  void Xquare::move(const point_t& point)
  {
    position_ = point;
  }

  void Xquare::move(double dx, double dy)
  {
    position_.x += dx;
    position_.y += dy;
  }

  void Xquare::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    diagonal_ *= coefficient;
  }
}

aristov::Shape* aristov::Xquare::clone() const
{
  return new Xquare(diagonal_, position_);
}
