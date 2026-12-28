#include "rectangle.hpp"
#include <stdexcept>
#include "geometry.hpp"

yuzhakov::Rectangle::Rectangle(const point_t& min, const point_t& max):
  min_(min),
  max_(max)
{
  if ((min.x >= max.x) || (min.y >= max.y))
  {
    throw std::invalid_argument("Rectangle: bad corners");
  }
}

double yuzhakov::Rectangle::getArea() const
{
  const double width = max_.x - min_.x;
  const double height = max_.y - min_.y;
  return width * height;
}

yuzhakov::rectangle_t yuzhakov::Rectangle::getFrameRect() const
{
  return makeFrame(min_, max_);
}

void yuzhakov::Rectangle::move(const point_t& point)
{
  const point_t center = getFrameRect().pos;
  move(point.x - center.x, point.y - center.y);
}

void yuzhakov::Rectangle::move(const double dx, const double dy)
{
  min_ = shift(min_, dx, dy);
  max_ = shift(max_, dx, dy);
}

void yuzhakov::Rectangle::scale(const double ratio)
{
  checkRatio(ratio);
  const point_t center = getFrameRect().pos;
  min_ = scalePoint(min_, center, ratio);
  max_ = scalePoint(max_, center, ratio);
}

yuzhakov::Shape* yuzhakov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
