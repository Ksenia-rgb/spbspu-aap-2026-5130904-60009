#include "rectangle.hpp"
#include <iostream>

stamboliyski::Rectangle::Rectangle(double width, double height, double pos_x, double pos_y)
{
  rectangle_.width = width;
  rectangle_.height = height;
  rectangle_.pos.x = pos_x;
  rectangle_.pos.y = pos_y;
}
stamboliyski::Shape *stamboliyski::Rectangle::clone() const
{
  Rectangle *const r = new Rectangle(*this);
  return r;
}
double stamboliyski::Rectangle::getArea() const
{
  return rectangle_.width * rectangle_.height;
}
stamboliyski::rectangle_t stamboliyski::Rectangle::getFrameRect() const
{
  return rectangle_;
}
void stamboliyski::Rectangle::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    rectangle_.pos.x = x;
    rectangle_.pos.y = y;
  }
  else
  {
    rectangle_.pos.x += x;
    rectangle_.pos.y += y;
  }
}
void stamboliyski::Rectangle::scale(double scale)
{
  if (scale > 0)
  {
    rectangle_.width *= scale;
    rectangle_.height *= scale;
  }
  else
  {
    throw std::logic_error("scale <= 0");
  }
}
