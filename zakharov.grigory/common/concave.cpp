#include <concave.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double TWO = 2.0;
}

namespace {
  double cross(point_t a, point_t b, point_t c)
  {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
  }
}

Concave::Concave(point_t first, point_t second, point_t third, point_t fourth):
  vertices_{first, second, third, fourth},
  center_index_(0)
{
  double turns[4]{};
  int positive_turns = 0;
  for (int i = 0; i < 4; ++i) {
    turns[i] = cross(vertices_[(i + 3) % 4], vertices_[i], vertices_[(i + 1) % 4]);
    if (!std::isfinite(turns[i]) || turns[i] == 0.0) {
      throw std::invalid_argument("Invalid or collinear vertices");
    }
    if (turns[i] > 0.0) {
      ++positive_turns;
    }
  }
  if (positive_turns != 1 && positive_turns != 3) {
    throw std::invalid_argument("Expected a simple concave quadrilateral");
  }
  for (int i = 0; i < 4; ++i) {
    if ((turns[i] > 0.0) == (positive_turns == 1)) {
      center_index_ = i;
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
  return std::abs(first + second) / TWO;
}

rectangle_t Concave::getFrameRect() const
{
  double min_x = vertices_[0].x;
  double max_x = min_x;
  double min_y = vertices_[0].y;
  double max_y = min_y;
  for (const point_t vertex : vertices_) {
    min_x = std::min(min_x, vertex.x);
    max_x = std::max(max_x, vertex.x);
    min_y = std::min(min_y, vertex.y);
    max_y = std::max(max_y, vertex.y);
  }
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
}

void Concave::move(point_t position)
{
  const point_t center = vertices_[center_index_];
  move(position.x - center.x, position.y - center.y);
}

void Concave::move(double dx, double dy)
{
  for (point_t& vertex : vertices_) {
    vertex.x += dx;
    vertex.y += dy;
  }
}

void Concave::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be finite and positive");
  }
  const point_t center = vertices_[center_index_];
  for (point_t& vertex : vertices_) {
    vertex.x = center.x + (vertex.x - center.x) * factor;
    vertex.y = center.y + (vertex.y - center.y) * factor;
  }
}
