#include <cmath>
#include <stdexcept>
#include "rubber.hpp"

stamboliyski::Rubber::Rubber(double ic_rad, double oc_rad, double ic_px, double ic_py, double oc_px, double oc_py)
{
  if (ic_rad <= 0 || oc_rad <= 0)
  {
    throw std::invalid_argument("Invalid radius value");
  }
  const double in_out_posx_diff = oc_px - ic_px;
  const double in_out_posy_diff = oc_py - ic_py;
  const double vector_lenght = std::sqrt(in_out_posx_diff * in_out_posx_diff + in_out_posy_diff * in_out_posy_diff);
  if (ic_rad + vector_lenght >= oc_rad)
  {
    throw std::invalid_argument("Inner circle exceeds the confines of the outer one");
  }
  inn_circ_rad_ = ic_rad;
  out_circ_rad_ = oc_rad;
  inn_circ_posx_ = ic_px;
  inn_circ_posy_ = ic_py;
  out_circ_posx_ = oc_px;
  out_circ_posy_ = oc_py;
}
stamboliyski::Shape *stamboliyski::Rubber::clone() const
{
  Rubber *const r = new Rubber(*this);
  return r;
}
double stamboliyski::Rubber::getArea() const
{
  return pi * out_circ_rad_ * out_circ_rad_ - pi * inn_circ_rad_ * inn_circ_rad_;
}
stamboliyski::rectangle_t stamboliyski::Rubber::getFrameRect() const
{
  const double rec_side = out_circ_rad_ * 2;
  rectangle_t rect = {rec_side, rec_side, {out_circ_posx_, out_circ_posy_}};
  return rect;
}
void stamboliyski::Rubber::move(double x, double y, int mode)
{
  if (mode == 0)
  {
    const double in_out_posx_difference = out_circ_posx_ - inn_circ_posx_;
    const double in_out_posy_difference = out_circ_posy_ - inn_circ_posy_;
    inn_circ_posx_ = x;
    inn_circ_posy_ = y;
    out_circ_posx_ = in_out_posx_difference + inn_circ_posx_;
    out_circ_posy_ = in_out_posy_difference + inn_circ_posy_;
  }
  else
  {
    inn_circ_posx_ += x;
    inn_circ_posy_ += y;
    out_circ_posx_ += x;
    out_circ_posy_ += y;
  }
}
void stamboliyski::Rubber::scale(double scale)
{
  double in_out_posx_difference = out_circ_posx_ - inn_circ_posx_;
  double in_out_posy_difference = out_circ_posy_ - inn_circ_posy_;
  in_out_posx_difference *= scale;
  in_out_posy_difference *= scale;
  out_circ_posx_ = in_out_posx_difference + inn_circ_posx_;
  out_circ_posy_ = in_out_posy_difference + inn_circ_posy_;
  inn_circ_rad_ *= scale;
  out_circ_rad_ *= scale;
}
