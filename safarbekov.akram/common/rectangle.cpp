#include "rectangle.hpp"
#include <stdexcept>

safarbekov::Rectangle::Rectangle(const point_t & pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("Rectangle: width and height must be positive");
  }
}

double safarbekov::Rectangle::getArea() const
{
  return width_ * height_;
}

safarbekov::rectangle_t safarbekov::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void safarbekov::Rectangle::move(const point_t & pos)
{
  pos_ = pos;
}

void safarbekov::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void safarbekov::Rectangle::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Rectangle: scale factor must be positive");
  }
  width_ *= k;
  height_ *= k;
}
