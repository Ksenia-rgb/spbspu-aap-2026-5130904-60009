#include "xquare.hpp"
#include <cmath>

stamboliyski::Xquare::Xquare(double side, double pos_x, double pos_y)
{
  side_ = side;
  pos_x_ = pos_x;
  pos_y_ = pos_y;
}
stamboliyski::Shape *stamboliyski::Xquare::clone() const
{
  Xquare *const x = new Xquare(*this);
  return x;
}
double stamboliyski::Xquare::getArea() const
{
  return side_ * side_;
}
stamboliyski::rectangle_t stamboliyski::Xquare::getFrameRect() const
{
  const double rec_side = side_ * std::sqrt(2);
  rectangle_t rect = {rec_side, rec_side, {pos_x_, pos_y_}};
  return rect;
}
void stamboliyski::Xquare::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    pos_x_ = x;
    pos_y_ = y;
  }
  else
  {
    pos_x_ += x;
    pos_y_ += y;
  }
}
void stamboliyski::Xquare::scale(double scale)
{
  side_ *= scale;
}
