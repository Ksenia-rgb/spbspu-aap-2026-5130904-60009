#include "ring.hpp"
#include <stdexcept>

namespace chugunov {
  namespace {
    constexpr double PI = 3.14;
    constexpr double DIAMETER_FACTOR = 2.0;
  }

  Ring::Ring(point_t pos, double outer, double inner):
    pos_(pos),
    outer_(outer),
    inner_(inner)
  {
    if (inner <= 0.0 || outer <= inner) {
      throw std::invalid_argument("need 0 < in < out");
    }
  }

  double Ring::getArea() const
  {
    return PI * (outer_ * outer_ - inner_ * inner_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    return {DIAMETER_FACTOR * outer_, DIAMETER_FACTOR * outer_, pos_};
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
      throw std::invalid_argument("scale need to be pos");
    }
    outer_ *= k;
    inner_ *= k;
  }
}
