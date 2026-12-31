#include <cmath>
#include <stdexcept>
#include "concave.hpp"
constexpr double con_magic_two = 2.0;
savkin::Concave::Concave(const point_t& p1, const point_t& p2, const point_t& p3, const point_t& p4):
  p1_(p1),
  p2_(p2),
  p3_(p3),
  p4_(p4)
{}

double savkin::Concave::getArea() const
{
  double area = 0;
  const point_t points[] = {p1_, p2_, p3_, p4_};
  for (int i = 0; i < 4; ++i)
  {
    const int j = (i + 1) % 4;
    area += (points[i].x * points[j].y - points[j].x * points[i].y);
  }
  return std::abs(area) / con_magic_two;
}

savkin::rectangle_t savkin::Concave::getFrameRect() const noexcept
{
  const double min_x = std::min(std::min(p1_.x, p2_.x), std::min(p3_.x, p4_.x));
  const double max_x = std::max(std::max(p1_.x, p2_.x), std::max(p3_.x, p4_.x));
  const double min_y = std::min(std::min(p1_.y, p2_.y), std::min(p3_.y, p4_.y));
  const double max_y = std::max(std::max(p1_.y, p2_.y), std::max(p3_.y, p4_.y));

  return {
      max_x - min_x, max_y - min_y, {min_x + (max_x - min_x) / con_magic_two, min_y + (max_y - min_y) / con_magic_two}};
}
savkin::Shape* savkin::Concave::duplicate() const
{
  return new Concave(*this);
}

void savkin::Concave::move(const point_t& pos)
{
  move(pos.x - p4_.x, pos.y - p4_.y);
}

void savkin::Concave::move(double dx, double dy)
{
  p1_.x += dx;
  p1_.y += dy;
  p2_.x += dx;
  p2_.y += dy;
  p3_.x += dx;
  p3_.y += dy;
  p4_.x += dx;
  p4_.y += dy;
}

void savkin::Concave::scale(double factor)
{
  if (factor < 0.0)
  {
    throw std::invalid_argument("Фактор должен быть >= 0");
  }
  p1_.x = p4_.x + (p1_.x - p4_.x) * factor;
  p1_.y = p4_.y + (p1_.y - p4_.y) * factor;

  p2_.x = p4_.x + (p2_.x - p4_.x) * factor;
  p2_.y = p4_.y + (p2_.y - p4_.y) * factor;

  p3_.x = p4_.x + (p3_.x - p4_.x) * factor;
  p3_.y = p4_.y + (p3_.y - p4_.y) * factor;
}

