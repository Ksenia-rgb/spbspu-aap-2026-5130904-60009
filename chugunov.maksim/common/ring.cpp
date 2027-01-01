#include "ring.hpp"
#include <stdexcept>

namespace chugunov {
  namespace {
    const double PI = 3.14;
  }

  Ring::Ring(point_t pos, double outer, double inner):
    pos_(pos),
    outer_(outer),
    inner_(inner)
  {
    if (inner <= 0.0 || outer <= inner) {
      throw std::invalid_argument("need 0 < inner < outer");
    }
  }

  double Ring::getArea() const
  {
    return PI * (outer_ * outer_ - inner_ * inner_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    return {2.0 * outer_, 2.0 * outer_, pos_};
  }

  void Ring::move(point_t p)
  {
    pos_ = p;
  }

  void Ring::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ring::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale must be pos");
    }
    outer_ *= k;
    inner_ *= k;
  }

  Shape *Ring::clone() const
  {
    return new Ring(*this);
  }
}
