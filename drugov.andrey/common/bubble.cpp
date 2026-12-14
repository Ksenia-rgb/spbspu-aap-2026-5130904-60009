#include "bubble.hpp"
#include "base-types.hpp"
#include "shape.hpp"
namespace drugov
{
  Bubble::Bubble(const point_t &pos, const point_t &circle_center, double radius):
    pos_(pos),
    circle_center_(circle_center),
    radius_(radius)
  {}

  Shape *Bubble::clone() const
  {
    return new Bubble(*this);
  }

  double Bubble::getArea() const
  {
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double diameter = two * radius_;
    return {diameter, diameter, circle_center_};
  }

  void Bubble::move(const point_t &point)
  {
    move(point.x - pos_.x, point.y - pos_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circle_center_.x += dx;
    circle_center_.y += dy;
  }

  void Bubble::scale(double factor)
  {
    circle_center_.x = pos_.x + (circle_center_.x - pos_.x) * factor;
    circle_center_.y = pos_.y + (circle_center_.y - pos_.y) * factor;
    radius_ *= factor;
  }
}
