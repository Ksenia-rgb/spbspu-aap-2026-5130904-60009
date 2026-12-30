#include <ellipse.hpp>

#include <cmath>
#include <stdexcept>

namespace {
  constexpr double TWO = 2.0;
}

Ellipse::Ellipse(double radius_x, double radius_y, point_t center):
  radius_x_(radius_x),
  radius_y_(radius_y),
  center_(center)
{
  if (!std::isfinite(radius_x_) || !std::isfinite(radius_y_) || radius_x_ <= 0.0 || radius_y_ <= 0.0
      || !std::isfinite(center_.x) || !std::isfinite(center_.y)) {
    throw std::invalid_argument("Ellipse radii and center must be finite; radii must be positive");
  }
}

Ellipse* Ellipse::clone() const
{
  return new Ellipse(*this);
}

double Ellipse::getArea() const
{
  return std::acos(-1.0) * radius_x_ * radius_y_;
}

rectangle_t Ellipse::getFrameRect() const
{
  return {TWO * radius_x_, TWO * radius_y_, center_};
}

void Ellipse::move(point_t position)
{
  center_ = position;
}

void Ellipse::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Ellipse::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  radius_x_ *= factor;
  radius_y_ *= factor;
}
