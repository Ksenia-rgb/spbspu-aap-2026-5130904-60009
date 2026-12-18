#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include "geometry.hpp"

namespace skakov
{
  constexpr double half = 0.5;
  constexpr double vertex_count = 3.0;

  point_t scalePoint(const point_t& point, const point_t& center, double factor);
}

skakov::point_t skakov::scalePoint(const point_t& point, const point_t& center, double factor)
{
  return {center.x + (point.x - center.x) * factor, center.y + (point.y - center.y) * factor};
}

skakov::Triangle::Triangle(const point_t& first, const point_t& second, const point_t& third):
  first_(first),
  second_(second),
  third_(third)
{
  checkPoint(first_);
  checkPoint(second_);
  checkPoint(third_);
  checkPositive(calculateArea(), "triangle vertices must not be collinear");
}

double skakov::Triangle::getArea() const
{
  return calculateArea();
}

skakov::rectangle_t skakov::Triangle::getFrameRect() const
{
  const double left = std::min({first_.x, second_.x, third_.x});
  const double right = std::max({first_.x, second_.x, third_.x});
  const double bottom = std::min({first_.y, second_.y, third_.y});
  const double top = std::max({first_.y, second_.y, third_.y});
  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
}

void skakov::Triangle::move(const point_t& pos)
{
  checkPoint(pos);
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void skakov::Triangle::move(double dx, double dy)
{
  *this = Triangle({first_.x + dx, first_.y + dy}, {second_.x + dx, second_.y + dy}, {third_.x + dx, third_.y + dy});
}

void skakov::Triangle::scale(double factor)
{
  checkScaleFactor(factor);
  const point_t center = getCenter();
  *this = Triangle(
      scalePoint(first_, center, factor), scalePoint(second_, center, factor), scalePoint(third_, center, factor));
}

double skakov::Triangle::calculateArea() const
{
  const double first_part = (second_.x - first_.x) * (third_.y - first_.y);
  const double second_part = (third_.x - first_.x) * (second_.y - first_.y);
  return std::abs(first_part - second_part) * half;
}

skakov::point_t skakov::Triangle::getCenter() const
{
  return {(first_.x + second_.x + third_.x) / vertex_count, (first_.y + second_.y + third_.y) / vertex_count};
}
