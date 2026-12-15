#include "rectangle.hpp"
#include <iostream>

Rectangle::Rectangle(double width, double height, double posX, double posY)
{
  rectangle_.width = width;
  rectangle_.height = height;
  rectangle_.pos.x = posX;
  rectangle_.pos.y = posY;
}
Shape *Rectangle::clone() const
{
  Rectangle *r = new Rectangle(*this);
  return r;
}
double Rectangle::getArea() const
{
  return rectangle_.width * rectangle_.height;
}
rectangle_t Rectangle::getFrameRect() const
{
  return rectangle_;
}
void Rectangle::move(double x, double y, int mode)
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
void Rectangle::scale(double scale)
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