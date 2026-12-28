#include <ring.hpp>
#include <cmath>
#include <stdexcept>

soloviev::Ring::Ring(double outer, double inner, const point_t &pos):
  outer_(outer),
  inner_(inner),
  pos_(pos)
{
  if (!(outer > inner && inner > 0.0) || !std::isfinite(outer)
      || !std::isfinite(pos.x) || !std::isfinite(pos.y)) {
    throw std::invalid_argument("Invalid ring");
  }
}

double soloviev::Ring::getArea() const
{
  const double PI = std::acos(-1.0);
  return PI * (outer_ - inner_) * (outer_ + inner_);
}

soloviev::rectangle_t soloviev::Ring::getFrameRect() const
{
  return {2.0 * outer_, 2.0 * outer_, pos_};
}

void soloviev::Ring::move(const point_t &pos)
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y)) {
    throw std::invalid_argument("Invalid position");
  }
  pos_ = pos;
}

void soloviev::Ring::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void soloviev::Ring::scale(double k)
{
  const double OUTER = outer_ * k;
  const double INNER = inner_ * k;
  if (!(OUTER > INNER && INNER > 0.0) || !std::isfinite(OUTER)) {
    throw std::invalid_argument("Invalid scale");
  }
  outer_ = OUTER;
  inner_ = INNER;
}

soloviev::Shape *soloviev::Ring::clone() const
{
  return new Ring(*this);
}
