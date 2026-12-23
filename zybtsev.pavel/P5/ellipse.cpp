#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

Ellipse::Ellipse(point_t pos, double a, double b):
  a_(a),
  b_(b),
  pos_(pos)
{
  if (!std::isfinite(a_) || !std::isfinite(b_) || a_ <= 0.0 || b_ <= 0.0 || !std::isfinite(pos_.x)
      || !std::isfinite(pos_.y))
  {
    throw std::invalid_argument("Invalid ellipse parameters");
  }
}

double Ellipse::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * a_ * b_;
}

rectangle_t Ellipse::getFrameRect() const
{
  const double width = 2.0 * a_;
  const double height = 2.0 * b_;
  return {width, height, pos_};
}

void Ellipse::move(point_t pos)
{
  pos_ = pos;
}

void Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void Ellipse::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0 || !std::isfinite(a_ * factor) || !std::isfinite(b_ * factor))
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  a_ *= factor;
  b_ *= factor;
}
