#include "ring.hpp"

#include <cmath>
#include <stdexcept>

namespace zybtsev
{
  Ring::Ring(point_t pos, double outer_radius, double inner_radius):
    outer_radius_(outer_radius),
    inner_radius_(inner_radius),
    pos_(pos)
  {
    if (!std::isfinite(outer_radius_) || !std::isfinite(inner_radius_) || !std::isfinite(pos_.x)
        || !std::isfinite(pos_.y) || outer_radius_ <= 0.0 || inner_radius_ <= 0.0 || inner_radius_ >= outer_radius_)
    {
      throw std::invalid_argument("Invalid ring parameters");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = 2.0 * outer_radius_;
    return {diameter, diameter, pos_};
  }

  void Ring::move(point_t pos)
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
    {
      throw std::invalid_argument("Invalid position");
    }

    pos_ = pos;
  }

  void Ring::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid displacement");
    }

    pos_.x += dx;
    pos_.y += dy;
  }

  void Ring::scale(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }

    outer_radius_ *= factor;
    inner_radius_ *= factor;
  }

  Ring* Ring::clone() const
  {
    return new Ring(*this);
  }
}
