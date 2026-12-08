#include "rectangle.hpp"
#include "geometry.hpp"

berezin::Rectangle::Rectangle(double width, double height, const point_t& pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  detail::checkPositive(width_, "rectangle width must be finite and positive");
  detail::checkPositive(height_, "rectangle height must be finite and positive");
  detail::checkedPositiveProduct(width_, height_);
  detail::checkPoint(pos_);
  detail::checkedFrameBounds({width_, height_, pos_});
}

berezin::Shape* berezin::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double berezin::Rectangle::getArea() const
{
  return detail::checkedPositiveProduct(width_, height_);
}

berezin::rectangle_t berezin::Rectangle::getFrameRect() const noexcept
{
  return {width_, height_, pos_};
}

void berezin::Rectangle::move(const point_t& pos)
{
  detail::checkPoint(pos);
  detail::checkedFrameBounds({width_, height_, pos});
  pos_ = pos;
}

void berezin::Rectangle::move(double dx, double dy)
{
  move(detail::translate(pos_, dx, dy));
}

void berezin::Rectangle::scale(double factor)
{
  detail::checkScaleFactor(factor);
  const double width = detail::checkedPositiveProduct(width_, factor);
  const double height = detail::checkedPositiveProduct(height_, factor);
  *this = Rectangle(width, height, pos_);
}
