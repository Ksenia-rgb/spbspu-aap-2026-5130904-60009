#include <ellipse.hpp>

#include <cmath>
#include <stdexcept>

Ellipse::Ellipse(double radiusX, double radiusY, point_t center):
  radiusX_(radiusX),
  radiusY_(radiusY),
  center_(center)
{
  if (!std::isfinite(radiusX_) || !std::isfinite(radiusY_) || radiusX_ <= 0.0 || radiusY_ <= 0.0
      || !std::isfinite(center_.x) || !std::isfinite(center_.y))
  {
    throw std::invalid_argument("Ellipse radii and center must be finite; radii must be positive");
  }
}

Ellipse* Ellipse::clone() const
{
  return new Ellipse(*this);
}

double Ellipse::getArea() const
{
  return std::acos(-1.0) * radiusX_ * radiusY_;
}

rectangle_t Ellipse::getFrameRect() const
{
  return {2.0 * radiusX_, 2.0 * radiusY_, center_};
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
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  radiusX_ *= factor;
  radiusY_ *= factor;
}
