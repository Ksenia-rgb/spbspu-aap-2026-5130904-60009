#include "rectangle.hpp"
#include "geometry.hpp"

skakov::Rectangle::Rectangle(double width, double height, const point_t& pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  checkPositive(width_, "rectangle width must be positive");
  checkPositive(height_, "rectangle height must be positive");
  checkPoint(pos_);
}

double skakov::Rectangle::getArea() const
{
  return width_ * height_;
}

skakov::rectangle_t skakov::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void skakov::Rectangle::move(const point_t& pos)
{
  checkPoint(pos);
  pos_ = pos;
}

void skakov::Rectangle::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void skakov::Rectangle::scale(double factor)
{
  checkScaleFactor(factor);
  *this = Rectangle(width_ * factor, height_ * factor, pos_);
}
