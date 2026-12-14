#include <rectangle.hpp>

#include <cmath>
#include <stdexcept>

Rectangle::Rectangle(double width, double height, point_t center):
  width_(width),
  height_(height),
  center_(center)
{
  if (!std::isfinite(width_) || !std::isfinite(height_) || width_ <= 0.0 || height_ <= 0.0 || !std::isfinite(center_.x)
      || !std::isfinite(center_.y))
  {
    throw std::invalid_argument("Rectangle dimensions and center must be finite; dimensions must be positive");
  }
}

Rectangle* Rectangle::clone() const
{
  return new Rectangle(*this);
}

double Rectangle::getArea() const
{
  return width_ * height_;
}

rectangle_t Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void Rectangle::move(point_t position)
{
  center_ = position;
}

void Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  width_ *= factor;
  height_ *= factor;
}
