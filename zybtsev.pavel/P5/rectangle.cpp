#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

Rectangle::Rectangle(point_t pos, double width, double height):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (!std::isfinite(width_) || !std::isfinite(height_) || width_ <= 0.0 || height_ <= 0.0 || !std::isfinite(pos_.x)
      || !std::isfinite(pos_.y))
  {
    throw std::invalid_argument("Invalid rectangle parametrs");
  }
}

double Rectangle::getArea() const
{
  return width_ * height_;
}

rectangle_t Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void Rectangle::move(point_t pos)
{
  pos_ = pos;
}

void Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0 || !std::isfinite(width_ * factor) || !std::isfinite(height_ * factor))
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  width_ *= factor;
  height_ *= factor;
}
