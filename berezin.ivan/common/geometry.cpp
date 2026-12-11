#include "geometry.hpp"
#include <limits>
#include <stdexcept>

namespace berezin
{
  namespace detail
  {
    constexpr long double half = 0.5L;
    constexpr long double infinity = std::numeric_limits< long double >::infinity();
    constexpr double double_limit = std::numeric_limits< double >::max();

    static bool isFinite(long double value) noexcept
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

double berezin::detail::convertToDouble(long double value)
{
  if (!isFinite(value) || (value < -double_limit) || (value > double_limit))
  {
    throw std::range_error("geometry is outside the range of double");
  }
  return static_cast< double >(value);
}

double berezin::detail::checkedPositiveDouble(long double value)
{
  const double result = convertToDouble(value);
  if (result <= 0.0)
  {
    throw std::range_error("geometry requires a representable positive dimension or area");
  }
  return result;
}

double berezin::detail::checkedPositiveProduct(double left, double right)
{
  return checkedPositiveDouble(static_cast< long double >(left) * right);
}

berezin::point_t berezin::detail::translate(const point_t& point, long double dx, long double dy)
{
  return {convertToDouble(point.x + dx), convertToDouble(point.y + dy)};
}

berezin::detail::bounds_t berezin::detail::checkedFrameBounds(const rectangle_t& frame)
{
  const long double half_width = frame.width * half;
  const long double half_height = frame.height * half;
  const long double left = frame.pos.x - half_width;
  const long double right = frame.pos.x + half_width;
  const long double bottom = frame.pos.y - half_height;
  const long double top = frame.pos.y + half_height;
  if (!(left < right) || !(bottom < top))
  {
    throw std::range_error("frame dimensions lost precision");
  }
  return {left, right, bottom, top};
}

void berezin::detail::extendBounds(bounds_t& bounds, long double x, long double y) noexcept
{
  bounds.left = (x < bounds.left) ? x : bounds.left;
  bounds.right = (x > bounds.right) ? x : bounds.right;
  bounds.bottom = (y < bounds.bottom) ? y : bounds.bottom;
  bounds.top = (y > bounds.top) ? y : bounds.top;
}

berezin::rectangle_t berezin::detail::makeFrame(const bounds_t& bounds)
{
  const long double width = bounds.right - bounds.left;
  const long double height = bounds.top - bounds.bottom;
  const long double center_x = bounds.left * half + bounds.right * half;
  const long double center_y = bounds.bottom * half + bounds.top * half;
  const point_t center{convertToDouble(center_x), convertToDouble(center_y)};
  return {checkedPositiveDouble(width), checkedPositiveDouble(height), center};
}
