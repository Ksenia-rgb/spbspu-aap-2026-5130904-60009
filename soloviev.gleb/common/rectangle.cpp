#include <rectangle.hpp>
#include <cmath>
#include <stdexcept>

soloviev::Rectangle::Rectangle(double width, double height, const point_t &pos):
  rect_{width, height, pos}
{
  if (!(width > 0.0 && height > 0.0) || !std::isfinite(width) || !std::isfinite(height)
      || !std::isfinite(pos.x) || !std::isfinite(pos.y)) {
    throw std::invalid_argument("Invalid rectangle");
  }
}

double soloviev::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

soloviev::rectangle_t soloviev::Rectangle::getFrameRect() const
{
  return rect_;
}

void soloviev::Rectangle::move(const point_t &pos)
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y)) {
    throw std::invalid_argument("Invalid position");
  }
  rect_.pos = pos;
}

void soloviev::Rectangle::move(double dx, double dy)
{
  move({rect_.pos.x + dx, rect_.pos.y + dy});
}

void soloviev::Rectangle::scale(double k)
{
  const double W = rect_.width * k;
  const double H = rect_.height * k;
  if (!(W > 0.0 && H > 0.0) || !std::isfinite(W) || !std::isfinite(H)) {
    throw std::invalid_argument("Invalid scale");
  }
  rect_.width = W;
  rect_.height = H;
}

soloviev::Shape *soloviev::Rectangle::clone() const
{
  return new Rectangle(*this);
}
