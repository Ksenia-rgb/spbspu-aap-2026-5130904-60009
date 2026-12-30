#include <cmath>
#include <stdexcept>
#include "rubber.hpp"

#define PI 3.14

stamboliyski::Rubber::Rubber(double in_c_rad, double out_c_rad, double in_c_pX, double in_c_pY, double out_c_pX, double out_c_pY)
{
  if (in_c_rad <= 0 || out_c_rad <= 0)
  {
    throw std::invalid_argument("Invalid radius value");
  }
  double in_out_posX_diff = out_c_pX - in_c_pX;
  double in_out_posY_diff = out_c_pY - in_c_pY;
  double vector_lenght = std::sqrt(in_out_posX_diff * in_out_posX_diff + in_out_posY_diff * in_out_posY_diff);
  if (in_c_rad + vector_lenght >= out_c_rad)
  {
    throw std::invalid_argument("Inner circle exceeds the confines of the outer one");
  }
  inn_circ_rad_ = in_c_rad;
  out_circ_rad_ = out_c_rad;
  inn_circ_posX_ = in_c_pX;
  inn_circ_posY_ = in_c_pY;
  out_circ_posX_ = out_c_pX;
  out_circ_posY_ = out_c_pY;
}
stamboliyski::Shape *stamboliyski::Rubber::clone() const
{
  Rubber *r = new Rubber(*this);
  return r;
}
double stamboliyski::Rubber::getArea() const
{
  return PI * out_circ_rad_ * out_circ_rad_ - PI * inn_circ_rad_ * inn_circ_rad_;
}
stamboliyski::rectangle_t stamboliyski::Rubber::getFrameRect() const
{
  double rec_side = out_circ_rad_ * 2;
  rectangle_t rect = {rec_side, rec_side, {out_circ_posX_, out_circ_posY_}};
  return rect;
}
void stamboliyski::Rubber::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    double in_out_posX_difference = out_circ_posX_ - inn_circ_posX_;
    double in_out_posY_difference = out_circ_posY_ - inn_circ_posY_;
    inn_circ_posX_ = x;
    inn_circ_posY_ = y;
    out_circ_posX_ = in_out_posX_difference + inn_circ_posX_;
    out_circ_posY_ = in_out_posY_difference + inn_circ_posY_;
  }
  else
  {
    inn_circ_posX_ += x;
    inn_circ_posY_ += y;
    out_circ_posX_ += x;
    out_circ_posY_ += y;
  }
}
void stamboliyski::Rubber::scale(double scale)
{
  double in_out_posX_difference = out_circ_posX_ - inn_circ_posX_;
  double in_out_posY_difference = out_circ_posY_ - inn_circ_posY_;
  in_out_posX_difference *= scale;
  in_out_posY_difference *= scale;
  out_circ_posX_ = in_out_posX_difference + inn_circ_posX_;
  out_circ_posY_ = in_out_posY_difference + inn_circ_posY_;
  inn_circ_rad_ *= scale;
  out_circ_rad_ *= scale;
}
