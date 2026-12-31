
#include <stdexcept>
#include "rectangle.hpp"

savkin::Rectangle::Rectangle(double width, double height, const point_t& pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (width_ < 0.0 || height_ < 0.0)
  {
    throw std::invalid_argument("Длина или высота должна быть > 0");
  }
}

double savkin::Rectangle::getArea() const
{
  return width_ * height_;
}
savkin::Shape* savkin::Rectangle::duplicate() const
{
  return new Rectangle(*this);
}
savkin::rectangle_t savkin::Rectangle::getFrameRect() const noexcept
{
  return {width_, height_, pos_};
}

void savkin::Rectangle::move(const point_t& pos)
{
  pos_ = pos;
}

void savkin::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void savkin::Rectangle::scale(double factor)
{
  if (factor < 0.0)
  {
    throw std::invalid_argument("Фактор должен быть >= 0");
  }
  width_ *= factor;
  height_ *= factor;
}

