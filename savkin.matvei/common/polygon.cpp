#include <cmath>
#include <stdexcept>
#include "polygon.hpp"

savkin::Polygon::Polygon(const point_t* points, size_t count):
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
  point_t* pointed = new point_t[count_];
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
    size_t j = (i + 1) % count_;
    area += (points_[i].x * points_[j].y - points_[j].x * points_[i].y);
  }
  return std::abs(area) / 2.0;
}
savkin::point_t savkin::Polygon::getCenter() const
{
  double signed_area = 0;
  double cx = 0, cy = 0;
  for (size_t i = 0; i < count_; ++i)
  {
    size_t j = (i + 1) % count_;
    double cross = points_[i].x * points_[j].y - points_[j].x * points_[i].y;
    signed_area += cross;
    cx += (points_[i].x + points_[j].x) * cross;
    cy += (points_[i].y + points_[j].y) * cross;
  }

  signed_area *= 0.5;

  cx /= (6.0 * signed_area);
  cy /= (6.0 * signed_area);
  return {cx, cy};
}

savkin::rectangle_t savkin::Polygon::getFrameRect() const noexcept
{
  double minX = points_[0].x, maxX = points_[0].x;
  double minY = points_[0].y, maxY = points_[0].y;

  for (size_t i = 0; i < count_; ++i)
  {
    minX = std::min(minX, points_[i].x);
    maxX = std::max(maxX, points_[i].x);
    minY = std::min(minY, points_[i].y);
    maxY = std::max(maxY, points_[i].y);
  }

  return {maxX - minX, maxY - minY, {minX + (maxX - minX) / 2.0, minY + (maxY - minY) / 2.0}};
}

void savkin::Polygon::move(const point_t& pos)
{
  point_t c = getCenter();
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
  point_t center = getCenter();
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i].x = center.x + (points_[i].x - center.x) * factor;
    points_[i].y = center.y + (points_[i].y - center.y) * factor;
  }
}

