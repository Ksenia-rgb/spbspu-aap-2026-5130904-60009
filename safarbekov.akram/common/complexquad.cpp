#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  using safarbekov::point_t;

  double cross(const point_t & a, const point_t & b)
  {
    return a.x * b.y - a.y * b.x;
  }

  bool findCross(const point_t & a, const point_t & b, const point_t & c, const point_t & d, point_t & result)
  {
    const double eps = 1e-12;
    point_t r = {b.x - a.x, b.y - a.y};
    point_t s = {d.x - c.x, d.y - c.y};
    double denom = cross(r, s);
    if (std::abs(denom) < eps)
    {
      return false;
    }
    point_t ac = {c.x - a.x, c.y - a.y};
    double t = cross(ac, s) / denom;
    double u = cross(ac, r) / denom;
    if (t <= 0.0 || t >= 1.0 || u <= 0.0 || u >= 1.0)
    {
      return false;
    }
    result = {a.x + t * r.x, a.y + t * r.y};
    return true;
  }

  double triangleArea(const point_t & a, const point_t & b, const point_t & c)
  {
    point_t ab = {b.x - a.x, b.y - a.y};
    point_t ac = {c.x - a.x, c.y - a.y};
    return std::abs(cross(ab, ac)) / 2.0;
  }
}

safarbekov::Complexquad::Complexquad(const point_t & a, const point_t & b, const point_t & c, const point_t & d):
  vertices_{a, b, c, d},
  center_{0.0, 0.0}
{
  if (findCross(a, b, c, d, center_))
  {
    return;
  }
  if (findCross(b, c, d, a, center_))
  {
    vertices_[0] = b;
    vertices_[1] = c;
    vertices_[2] = d;
    vertices_[3] = a;
    return;
  }
  throw std::invalid_argument("Complexquad: sides do not intersect");
}

double safarbekov::Complexquad::getArea() const
{
  return triangleArea(center_, vertices_[1], vertices_[2]) + triangleArea(center_, vertices_[3], vertices_[0]);
}

safarbekov::rectangle_t safarbekov::Complexquad::getFrameRect() const
{
  double minX = vertices_[0].x;
  double maxX = vertices_[0].x;
  double minY = vertices_[0].y;
  double maxY = vertices_[0].y;
  for (size_t i = 1; i < 4; ++i)
  {
    minX = std::min(minX, vertices_[i].x);
    maxX = std::max(maxX, vertices_[i].x);
    minY = std::min(minY, vertices_[i].y);
    maxY = std::max(maxY, vertices_[i].y);
  }
  return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}

void safarbekov::Complexquad::move(const point_t & pos)
{
  move(pos.x - center_.x, pos.y - center_.y);
}

void safarbekov::Complexquad::move(double dx, double dy)
{
  for (size_t i = 0; i < 4; ++i)
  {
    vertices_[i].x += dx;
    vertices_[i].y += dy;
  }
  center_.x += dx;
  center_.y += dy;
}

void safarbekov::Complexquad::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Complexquad: scale factor must be positive");
  }
  for (size_t i = 0; i < 4; ++i)
  {
    vertices_[i].x = center_.x + (vertices_[i].x - center_.x) * k;
    vertices_[i].y = center_.y + (vertices_[i].y - center_.y) * k;
  }
}
