#include "ellipse.hpp"

#include <cmath>
#include <stdexcept>

namespace zybtsev
{
  constexpr double two = 2.0;
  Ellipse::Ellipse(point_t pos, double a, double b):
    a_(a),
    b_(b),
    pos_(pos)
  {
    if (!std::isfinite(a_) || !std::isfinite(b_) || !std::isfinite(pos_.x) || !std::isfinite(pos_.y) || a_ <= 0.0
        || b_ <= 0.0)
    {
      throw std::invalid_argument("Invalid ellipse parameters");
    }
  }

  double Ellipse::getArea() const
  {
    return std::acos(-1.0) * a_ * b_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {two * a_, two * b_, pos_};
  }

  void Ellipse::move(point_t pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid position");
    }

    pos_ = pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }

    a_ *= factor;
    b_ *= factor;
  }

  Ellipse* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
