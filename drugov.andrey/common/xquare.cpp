#include "xquare.hpp"
#include "base-types.hpp"
#include "shape.hpp"
namespace drugov
{
  Xquare::Xquare(const point_t &pos, double side):
    pos_(pos),
    side_(side)
  {}

  Shape *Xquare::clone() const
  {
    return new Xquare(*this);
  }

  double Xquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xquare::getFrameRect() const
  {
    const double diagonal = side_ * sqrt_two;
    return {diagonal, diagonal, pos_};
  }

  void Xquare::move(const point_t &point)
  {
    pos_ = point;
  }

  void Xquare::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Xquare::scale(double factor)
  {
    side_ *= factor;
  }
}
