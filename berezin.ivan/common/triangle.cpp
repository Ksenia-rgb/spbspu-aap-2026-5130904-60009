#include "triangle.hpp"
#include <cmath>
#include <stdexcept>
#include "geometry.hpp"

namespace berezin
{
  constexpr long double vertex_count = 3.0L;
  constexpr long double identity_factor = 1.0L;
  constexpr long double half = 0.5L;

  long double distance(const point_t& first, const point_t& second) noexcept;
}

long double berezin::distance(const point_t& first, const point_t& second) noexcept
{
  const long double dx = static_cast< long double >(first.x) - second.x;
  const long double dy = static_cast< long double >(first.y) - second.y;
  return std::hypot(dx, dy);
}

berezin::Triangle::Triangle(const point_t& first, const point_t& second, const point_t& third):
  anchor_{},
  first_edge_{},
  second_edge_{}
{
  detail::checkPoint(first);
  detail::checkPoint(second);
  detail::checkPoint(third);

  const long double opposite = distance(second, third);
  const bool use_second = (opposite < distance(first, second)) && (opposite < distance(first, third));
  const point_t& anchor = use_second ? second : first;
  const point_t& neighbour = use_second ? first : second;
  anchor_ = {anchor.x, anchor.y};
  first_edge_ = {neighbour.x - anchor_.x, neighbour.y - anchor_.y};
  second_edge_ = {third.x - anchor_.x, third.y - anchor_.y};
  checkGeometry();
}

berezin::Shape* berezin::Triangle::clone() const
{
  return new Triangle(*this);
}

double berezin::Triangle::getArea() const noexcept
{
  return static_cast< double >(calculateArea());
}

berezin::rectangle_t berezin::Triangle::getFrameRect() const
{
  return makeFrameAt(anchor_);
}

void berezin::Triangle::move(const point_t& pos)
{
  detail::checkPoint(pos);
  const coordinates_t offset = getCentroidOffset();
  moveAnchor({pos.x - offset.x, pos.y - offset.y});
}

void berezin::Triangle::move(double dx, double dy)
{
  moveAnchor({anchor_.x + dx, anchor_.y + dy});
}

void berezin::Triangle::scale(double factor)
{
  detail::checkScaleFactor(factor);
  const coordinates_t offset = getCentroidOffset();
  const long double shift_factor = identity_factor - factor;
  const long double anchor_x = anchor_.x + shift_factor * offset.x;
  const long double anchor_y = anchor_.y + shift_factor * offset.y;

  Triangle scaled = *this;
  scaled.anchor_ = {anchor_x, anchor_y};
  scaled.first_edge_ = {first_edge_.x * factor, first_edge_.y * factor};
  scaled.second_edge_ = {second_edge_.x * factor, second_edge_.y * factor};
  scaled.checkGeometry();
  *this = scaled;
}

long double berezin::Triangle::calculateArea() const noexcept
{
  const long double xy = first_edge_.x * second_edge_.y;
  const long double yx = first_edge_.y * second_edge_.x;
  const long double cross_product = xy - yx;
  return std::abs(cross_product) * half;
}

berezin::Triangle::coordinates_t berezin::Triangle::getCentroidOffset() const noexcept
{
  const long double x = (first_edge_.x + second_edge_.x) / vertex_count;
  const long double y = (first_edge_.y + second_edge_.y) / vertex_count;
  return {x, y};
}

berezin::rectangle_t berezin::Triangle::makeFrameAt(const coordinates_t& anchor) const
{
  detail::bounds_t bounds{anchor.x, anchor.x, anchor.y, anchor.y};
  detail::extendBounds(bounds, anchor.x + first_edge_.x, anchor.y + first_edge_.y);
  detail::extendBounds(bounds, anchor.x + second_edge_.x, anchor.y + second_edge_.y);
  return detail::makeFrame(bounds);
}

void berezin::Triangle::moveAnchor(const coordinates_t& anchor)
{
  makeFrameAt(anchor);
  anchor_ = anchor;
}

void berezin::Triangle::checkGeometry() const
{
  const long double area = calculateArea();
  if (area == 0.0L)
  {
    throw std::invalid_argument("triangle vertices must not be collinear");
  }
  detail::checkedPositiveDouble(area);
  makeFrameAt(anchor_);
}
