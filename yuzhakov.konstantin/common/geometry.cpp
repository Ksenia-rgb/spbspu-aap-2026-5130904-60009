#include "geometry.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  const double half = 0.5;
}

yuzhakov::point_t yuzhakov::shift(const point_t& point, const double dx, const double dy)
{
  return point_t{point.x + dx, point.y + dy};
}

yuzhakov::point_t yuzhakov::scalePoint(const point_t& point, const point_t& center, const double ratio)
{
  const double x = center.x + (point.x - center.x) * ratio;
  const double y = center.y + (point.y - center.y) * ratio;
  return point_t{x, y};
}

void yuzhakov::checkRatio(const double ratio)
{
  if (!(ratio > 0.0))
  {
    throw std::invalid_argument("Bad scale ratio");
  }
}

double yuzhakov::cross(const point_t& origin, const point_t& a, const point_t& b)
{
  const double ax = a.x - origin.x;
  const double ay = a.y - origin.y;
  const double bx = b.x - origin.x;
  const double by = b.y - origin.y;
  return (ax * by) - (ay * bx);
}

double yuzhakov::getTriangleArea(const point_t& a, const point_t& b, const point_t& c)
{
  return std::abs(cross(a, b, c)) * half;
}

yuzhakov::rectangle_t yuzhakov::makeFrame(const point_t& min, const point_t& max)
{
  const double width = max.x - min.x;
  const double height = max.y - min.y;
  const point_t center{min.x + (width * half), min.y + (height * half)};
  return rectangle_t{width, height, center};
}

yuzhakov::point_t yuzhakov::getMin(const rectangle_t& frame)
{
  return point_t{frame.pos.x - (frame.width * half), frame.pos.y - (frame.height * half)};
}

yuzhakov::point_t yuzhakov::getMax(const rectangle_t& frame)
{
  return point_t{frame.pos.x + (frame.width * half), frame.pos.y + (frame.height * half)};
}

yuzhakov::rectangle_t yuzhakov::getFrame(const point_t* points, const size_t count)
{
  if ((points == nullptr) || (count == 0))
  {
    throw std::invalid_argument("No points");
  }
  point_t min = points[0];
  point_t max = points[0];
  for (size_t i = 1; i < count; ++i)
  {
    min.x = std::min(min.x, points[i].x);
    min.y = std::min(min.y, points[i].y);
    max.x = std::max(max.x, points[i].x);
    max.y = std::max(max.y, points[i].y);
  }
  return makeFrame(min, max);
}
