#include "bubble.hpp"
#include <stdexcept>

namespace chugunov {
  namespace {
    const double PI = 3.14;
  }

  Bubble::Bubble(point_t circle, double radius, point_t pos):
    circle_(circle),
    radius_(radius),
    pos_(pos)
  {
    if (radius <= 0.0) {
      throw std::invalid_argument("radius must be pos");
    }
    double const dx = pos.x - circle.x;
    double const dy = pos.y - circle.y;
    if (dx == 0.0 && dy == 0.0) {
      throw std::invalid_argument("center must not match circle center");
    }
    if (dx * dx + dy * dy >= radius * radius) {
      throw std::invalid_argument("center must be inside circle");
    }
  }

  double Bubble::getArea() const
  {
    return PI * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {2.0 * radius_, 2.0 * radius_, circle_};
  }

  void Bubble::move(point_t p)
  {
    move(p.x - pos_.x, p.y - pos_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circle_.x += dx;
    circle_.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale must be pos");
    }
    circle_.x = pos_.x + (circle_.x - pos_.x) * k;
    circle_.y = pos_.y + (circle_.y - pos_.y) * k;
    radius_ *= k;
  }

  Shape *Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
