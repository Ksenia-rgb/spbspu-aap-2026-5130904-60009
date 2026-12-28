#include "geometry.hpp"
#include <limits>
#include <stdexcept>

namespace berezin
{
  namespace detail
  {
    constexpr double half = 0.5;
    constexpr double infinity = std::numeric_limits< double >::infinity();

    static bool isFinite(double value) noexcept
    {
      return (value == value) && (value != infinity) && (value != -infinity);
    }
  }
}

void berezin::detail::checkPoint(const point_t& point)
{
  if (!isFinite(point.x) || !isFinite(point.y))
  {
    throw std::invalid_argument("point coordinates must be finite");
  }
}

void berezin::detail::checkPositive(double value, const char* message)
{
  if (!isFinite(value) || (value <= 0.0))
  {
    throw std::invalid_argument(message);
  }
}

void berezin::detail::checkScaleFactor(double factor)
{
  checkPositive(factor, "scale factor must be finite and positive");
}

double berezin::detail::checkedFinite(double value)
{
  if (!isFinite(value))
  {
    throw std::range_error("geometry is outside the range of double");
  }
  return value;
}

double berezin::detail::checkedPositiveResult(double value)
{
  if (!isFinite(value) || (value <= 0.0))
  {
    throw std::range_error("geometry requires a representable positive dimension or area");
  }
  return value;
}

double berezin::detail::checkedPositiveProduct(double left, double right)
{
  return checkedPositiveResult(left * right);
}

berezin::point_t berezin::detail::translate(const point_t& point, double dx, double dy)
{
  return {checkedFinite(point.x + dx), checkedFinite(point.y + dy)};
}

berezin::detail::bounds_t berezin::detail::checkedFrameBounds(const rectangle_t& frame)
{
  const double half_width = frame.width * half;
  const double half_height = frame.height * half;
  const double left = checkedFinite(frame.pos.x - half_width);
  const double right = checkedFinite(frame.pos.x + half_width);
  const double bottom = checkedFinite(frame.pos.y - half_height);
  const double top = checkedFinite(frame.pos.y + half_height);
  if (!(left < right) || !(bottom < top))
  {
    throw std::range_error("frame dimensions lost precision");
  }
  return {left, right, bottom, top};
}

void berezin::detail::extendBounds(bounds_t& bounds, double x, double y) noexcept
{
  bounds.left = (x < bounds.left) ? x : bounds.left;
  bounds.right = (x > bounds.right) ? x : bounds.right;
  bounds.bottom = (y < bounds.bottom) ? y : bounds.bottom;
  bounds.top = (y > bounds.top) ? y : bounds.top;
}

berezin::rectangle_t berezin::detail::makeFrame(const bounds_t& bounds)
{
  const double width = bounds.right - bounds.left;
  const double height = bounds.top - bounds.bottom;
  const point_t center{bounds.left * half + bounds.right * half, bounds.bottom * half + bounds.top * half};
  return {checkedPositiveResult(width), checkedPositiveResult(height), center};
}
