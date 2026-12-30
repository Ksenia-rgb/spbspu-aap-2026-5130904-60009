#include "triangle.hpp"
#include <cmath>
#include <stdexcept>
#include "geometry.hpp"

namespace berezin
{
  constexpr double vertex_count = 3.0;
  constexpr double half = 0.5;
  constexpr double identity_factor = 1.0;

  static double distance(const point_t& first, const point_t& second) noexcept
  {
    return std::hypot(first.x - second.x, first.y - second.y);
  }

  static point_t scaleVertex(const point_t& vertex, const point_t& center, double factor) noexcept
  {
    return {std::fma(factor, vertex.x - center.x, center.x), std::fma(factor, vertex.y - center.y, center.y)};
  }
}

berezin::Triangle::Triangle(const point_t& first, const point_t& second, const point_t& third):
  first_(first),
  second_(second),
  third_(third)
{
  detail::checkPoint(first_);
  detail::checkPoint(second_);
  detail::checkPoint(third_);

  const double opposite = distance(second_, third_);
  if ((opposite < distance(first_, second_)) && (opposite < distance(first_, third_)))
  {
    first_ = second;
    second_ = first;
  }

  const double area = getArea();
  if (area == 0.0)
  {
    throw std::invalid_argument("triangle vertices must not be collinear");
  }
  detail::checkedPositiveResult(area);
  getFrameRect();
}

berezin::Shape* berezin::Triangle::clone() const
{
  return new Triangle(*this);
}

double berezin::Triangle::getArea() const noexcept
{
  const double first_x = second_.x - first_.x;
  const double first_y = second_.y - first_.y;
  const double second_x = third_.x - first_.x;
  const double second_y = third_.y - first_.y;
  const double cross_product = first_x * second_y - first_y * second_x;
  return std::abs(cross_product) * half;
}

berezin::rectangle_t berezin::Triangle::getFrameRect() const
{
  detail::bounds_t bounds{first_.x, first_.x, first_.y, first_.y};
  detail::extendBounds(bounds, second_.x, second_.y);
  detail::extendBounds(bounds, third_.x, third_.y);
  return detail::makeFrame(bounds);
}

void berezin::Triangle::move(const point_t& pos)
{
  detail::checkPoint(pos);
  const point_t center = getCentroid();
  move(pos.x - center.x, pos.y - center.y);
}

void berezin::Triangle::move(double dx, double dy)
{
  *this = Triangle(
      detail::translate(first_, dx, dy), detail::translate(second_, dx, dy), detail::translate(third_, dx, dy));
}

void berezin::Triangle::scale(double factor)
{
  detail::checkScaleFactor(factor);
  if (factor == identity_factor)
  {
    return;
  }
  const point_t center = getCentroid();
  *this = Triangle(
      scaleVertex(first_, center, factor), scaleVertex(second_, center, factor), scaleVertex(third_, center, factor));
}

berezin::point_t berezin::Triangle::getCentroid() const noexcept
{
  const double x = first_.x / vertex_count + second_.x / vertex_count + third_.x / vertex_count;
  const double y = first_.y / vertex_count + second_.y / vertex_count + third_.y / vertex_count;
  return {x, y};
}
