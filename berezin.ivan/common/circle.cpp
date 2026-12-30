#include "circle.hpp"
#include <cmath>
#include "geometry.hpp"

namespace berezin
{
  constexpr double diameter_factor = 2.0;
  const double pi = std::acos(-1.0);
}

berezin::Circle::Circle(double radius, const point_t& pos):
  radius_(radius),
  pos_(pos)
{
  detail::checkPositive(radius_, "circle radius must be finite and positive");
  checkedArea(radius_);
  detail::checkPoint(pos_);
  detail::checkedFrameBounds(getFrameRect());
}

berezin::Shape* berezin::Circle::clone() const
{
  return new Circle(*this);
}

double berezin::Circle::getArea() const
{
  return checkedArea(radius_);
}

berezin::rectangle_t berezin::Circle::getFrameRect() const noexcept
{
  const double diameter = radius_ * diameter_factor;
  return {diameter, diameter, pos_};
}

void berezin::Circle::move(const point_t& pos)
{
  detail::checkPoint(pos);
  rectangle_t frame = getFrameRect();
  frame.pos = pos;
  detail::checkedFrameBounds(frame);
  pos_ = pos;
}

void berezin::Circle::move(double dx, double dy)
{
  move(detail::translate(pos_, dx, dy));
}

void berezin::Circle::scale(double factor)
{
  detail::checkScaleFactor(factor);
  const double radius = detail::checkedPositiveProduct(radius_, factor);
  *this = Circle(radius, pos_);
}

double berezin::Circle::checkedArea(double radius)
{
  return detail::checkedPositiveResult(pi * radius * radius);
}
