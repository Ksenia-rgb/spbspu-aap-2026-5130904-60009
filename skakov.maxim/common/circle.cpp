#include "circle.hpp"
#include "geometry.hpp"

namespace skakov
{
  constexpr double pi = 3.14159265358979323846;
  constexpr double diameter_factor = 2.0;
}

skakov::Circle::Circle(double radius, const point_t& pos):
  radius_(radius),
  pos_(pos)
{
  checkPositive(radius_, "circle radius must be positive");
  checkPoint(pos_);
}

double skakov::Circle::getArea() const
{
  return pi * radius_ * radius_;
}

skakov::rectangle_t skakov::Circle::getFrameRect() const
{
  const double diameter = radius_ * diameter_factor;
  return {diameter, diameter, pos_};
}

void skakov::Circle::move(const point_t& pos)
{
  checkPoint(pos);
  pos_ = pos;
}

void skakov::Circle::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void skakov::Circle::scale(double factor)
{
  checkScaleFactor(factor);
  *this = Circle(radius_ * factor, pos_);
}
