#include "rectangle.hpp"
#include "base-types.hpp"
#include "shape.hpp"
namespace drugov
{
  Rectangle::Rectangle(const point_t &pos, double width, double height):
    pos_(pos),
    width_(width),
    height_(height)
  {}

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t &point)
  {
    pos_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    width_ *= factor;
    height_ *= factor;
  }
}
