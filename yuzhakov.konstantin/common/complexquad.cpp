#include "complexquad.hpp"
#include <cstddef>
#include <stdexcept>
#include "geometry.hpp"

namespace
{
  bool isCrossing(
      const yuzhakov::point_t& a, const yuzhakov::point_t& b, const yuzhakov::point_t& c, const yuzhakov::point_t& d)
  {
    const double side1 = yuzhakov::cross(a, b, c);
    const double side2 = yuzhakov::cross(a, b, d);
    const double side3 = yuzhakov::cross(c, d, a);
    const double side4 = yuzhakov::cross(c, d, b);
    return ((side1 * side2) < 0.0) && ((side3 * side4) < 0.0);
  }

  yuzhakov::point_t getCrossing(
      const yuzhakov::point_t& a, const yuzhakov::point_t& b, const yuzhakov::point_t& c, const yuzhakov::point_t& d)
  {
    const double side1 = yuzhakov::cross(c, d, a);
    const double side2 = yuzhakov::cross(c, d, b);
    const double t = side1 / (side1 - side2);
    return yuzhakov::point_t{a.x + ((b.x - a.x) * t), a.y + ((b.y - a.y) * t)};
  }
}

yuzhakov::Complexquad::Complexquad(const point_t& a, const point_t& b, const point_t& c, const point_t& d):
  a_(a),
  b_(b),
  c_(c),
  d_(d)
{
  if (!isCrossing(a, b, c, d))
  {
    throw std::invalid_argument("Complexquad: AB and CD must cross");
  }
}

double yuzhakov::Complexquad::getArea() const
{
  const point_t center = getCenter();
  const double firstArea = getTriangleArea(center, b_, c_);
  const double secondArea = getTriangleArea(center, d_, a_);
  return firstArea + secondArea;
}

yuzhakov::rectangle_t yuzhakov::Complexquad::getFrameRect() const
{
  const point_t points[] = {a_, b_, c_, d_};
  const size_t count = sizeof(points) / sizeof(points[0]);
  return getFrame(points, count);
}

void yuzhakov::Complexquad::move(const point_t& point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void yuzhakov::Complexquad::move(const double dx, const double dy)
{
  a_ = shift(a_, dx, dy);
  b_ = shift(b_, dx, dy);
  c_ = shift(c_, dx, dy);
  d_ = shift(d_, dx, dy);
}

void yuzhakov::Complexquad::scale(const double ratio)
{
  checkRatio(ratio);
  const point_t center = getCenter();
  a_ = scalePoint(a_, center, ratio);
  b_ = scalePoint(b_, center, ratio);
  c_ = scalePoint(c_, center, ratio);
  d_ = scalePoint(d_, center, ratio);
}

yuzhakov::point_t yuzhakov::Complexquad::getCenter() const
{
  return getCrossing(a_, b_, c_, d_);
}

yuzhakov::Shape* yuzhakov::Complexquad::clone() const
{
  return new Complexquad(*this);
}
