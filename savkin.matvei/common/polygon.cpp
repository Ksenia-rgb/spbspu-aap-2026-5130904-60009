#include <cmath>
#include <stdexcept>
#include "polygon.hpp"

constexpr double pol_magic_two = 2.0;
savkin::Polygon::Polygon(point_t* points, size_t count):
  points_(points),
  count_(count)
{
  if (points_ == nullptr)
  {
    throw std::invalid_argument("Массив точек - нулевой указатель");
  }
  if (count < 3)
  {
    throw std::invalid_argument("Количество точек должно быть >= 3");
  }
}
savkin::Shape* savkin::Polygon::duplicate() const
{
  const point_t* pointed = new point_t[count_];
  if (pointed == nullptr)
  {
    throw std::invalid_argument("Массив точек - нулевой указатель");
  }
  for (size_t i = 0; i < count_; i++)
  {
    pointed[i] = points_[i];
  }
  return new Polygon(pointed, count_);
}
double savkin::Polygon::getArea() const
{
  double area = 0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t j = (i + 1) % count_;
    area += (points_[i].x * points_[j].y - points_[j].x * points_[i].y);
  }
  return std::abs(area) / pol_magic_two;
}
savkin::point_t savkin::Polygon::getCenter() const
{
  double signed_area = 0;
  double cx = 0, cy = 0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t j = (i + 1) % count_;
    const double cross = points_[i].x * points_[j].y - points_[j].x * points_[i].y;
    signed_area += cross;
    cx += (points_[i].x + points_[j].x) * cross;
    cy += (points_[i].y + points_[j].y) * cross;
  }

  signed_area /= pol_magic_two;

  cx /= (3 * pol_magic_two * signed_area);
  cy /= (3 * pol_magic_two * signed_area);
  return {cx, cy};
}

savkin::rectangle_t savkin::Polygon::getFrameRect() const noexcept
{
  double min_x = points_[0].x, max_x = points_[0].x;
  double min_y = points_[0].y, max_y = points_[0].y;

  for (size_t i = 0; i < count_; ++i)
  {
    min_x = std::min(min_x, points_[i].x);
    max_x = std::max(max_x, points_[i].x);
    min_y = std::min(min_y, points_[i].y);
    max_y = std::max(max_y, points_[i].y);
  }

  return {
      max_x - min_x, max_y - min_y, {min_x + (max_x - min_x) / pol_magic_two, min_y + (max_y - min_y) / pol_magic_two}};
}

void savkin::Polygon::move(const point_t& pos)
{
  const point_t c = getCenter();
  move(pos.x - c.x, pos.y - c.y);
}

void savkin::Polygon::move(double dx, double dy)
{
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i].x += dx;
    points_[i].y += dy;
  }
}

void savkin::Polygon::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Фактор должен быть > 0");
  }
  const point_t center = getCenter();
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i].x = center.x + (points_[i].x - center.x) * factor;
    points_[i].y = center.y + (points_[i].y - center.y) * factor;
  }
}

