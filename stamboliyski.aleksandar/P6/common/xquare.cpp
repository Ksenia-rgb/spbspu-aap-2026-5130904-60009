#include "xquare.hpp"
#include <cmath>

Xquare::Xquare(double side, double posX, double posY)
{
  side_ = side;
  posX_ = posX;
  posY_ = posY;
}
Shape *Xquare::clone() const
{
  Xquare *x = new Xquare(*this);
  return x;
}
double Xquare::getArea() const
{
  return side_ * side_;
}
rectangle_t Xquare::getFrameRect() const
{
  double rec_side = side_ * std::sqrt(2);
  rectangle_t rect = {rec_side, rec_side, {posX_, posY_}};
  return rect;
}
void Xquare::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    posX_ = x;
    posY_ = y;
  }
  else
  {
    posX_ += x;
    posY_ += y;
  }
}
void Xquare::scale(double scale)
{
  side_ *= scale;
}
