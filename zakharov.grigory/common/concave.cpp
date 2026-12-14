#include <concave.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  double cross(point_t a, point_t b, point_t c)
  {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
  }
}

Concave::Concave(point_t first, point_t second, point_t third, point_t fourth):
  vertices_{first, second, third, fourth},
  centerIndex_(0)
{
  double turns[4]{};
  int positiveTurns = 0;
  for (int i = 0; i < 4; ++i)
  {
    turns[i] = cross(vertices_[(i + 3) % 4], vertices_[i], vertices_[(i + 1) % 4]);
    if (!std::isfinite(turns[i]) || turns[i] == 0.0)
    {
      throw std::invalid_argument("Invalid or collinear vertices");
    }
    if (turns[i] > 0.0)
    {
      ++positiveTurns;
    }
  }
  if (positiveTurns != 1 && positiveTurns != 3)
  {
    throw std::invalid_argument("Expected a simple concave quadrilateral");
  }
  for (int i = 0; i < 4; ++i)
  {
    if ((turns[i] > 0.0) == (positiveTurns == 1))
    {
      centerIndex_ = i;
      break;
    }
  }
}

Concave* Concave::clone() const
{
  return new Concave(*this);
}

double Concave::getArea() const
{
  const double first = cross(vertices_[0], vertices_[1], vertices_[2]);
  const double second = cross(vertices_[0], vertices_[2], vertices_[3]);
  return std::abs(first + second) / 2.0;
}

rectangle_t Concave::getFrameRect() const
{
  double minX = vertices_[0].x;
  double maxX = minX;
  double minY = vertices_[0].y;
  double maxY = minY;
  for (const point_t vertex : vertices_)
  {
    minX = std::min(minX, vertex.x);
    maxX = std::max(maxX, vertex.x);
    minY = std::min(minY, vertex.y);
    maxY = std::max(maxY, vertex.y);
  }
  return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}

void Concave::move(point_t position)
{
  const point_t center = vertices_[centerIndex_];
  move(position.x - center.x, position.y - center.y);
}

void Concave::move(double dx, double dy)
{
  for (point_t& vertex : vertices_)
  {
    vertex.x += dx;
    vertex.y += dy;
  }
}

void Concave::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  const point_t center = vertices_[centerIndex_];
  for (point_t& vertex : vertices_)
  {
    vertex.x = center.x + (vertex.x - center.x) * factor;
    vertex.y = center.y + (vertex.y - center.y) * factor;
  }
}
