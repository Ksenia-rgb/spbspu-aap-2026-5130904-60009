#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace zybtsev
{
  Rectangle::Rectangle(point_t pos, double width, double height):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (!std::isfinite(width_) || !std::isfinite(height_) || !std::isfinite(pos_.x) || !std::isfinite(pos_.y)
        || width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle parameters");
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
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid position");
    }

    pos_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }

    width_ *= factor;
    height_ *= factor;
  }

  Rectangle* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
