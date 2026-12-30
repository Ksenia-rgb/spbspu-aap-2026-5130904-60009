#include "xquare.hpp"
#include <cmath>

stamboliyski::Xquare::Xquare(double side, double posX, double posY)
{
  side_ = side;
  posX_ = posX;
  posY_ = posY;
}
stamboliyski::Shape *stamboliyski::Xquare::clone() const
{
  Xquare *x = new Xquare(*this);
  return x;
}
double stamboliyski::Xquare::getArea() const
{
  return side_ * side_;
}
stamboliyski::rectangle_t stamboliyski::Xquare::getFrameRect() const
{
  double rec_side = side_ * std::sqrt(2);
  rectangle_t rect = {rec_side, rec_side, {posX_, posY_}};
  return rect;
}
void stamboliyski::Xquare::move(double x, double y, int mode)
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
void stamboliyski::Xquare::scale(double scale)
{
  side_ *= scale;
}
