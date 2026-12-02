#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include "base-types.hpp"

namespace berezin
{
  namespace detail
  {
    struct bounds_t
    {
      long double left;
      long double right;
      long double bottom;
      long double top;
    };

    void checkPoint(const point_t& point);
    void checkPositive(double value, const char* message);
    void checkScaleFactor(double factor);
    double convertToDouble(long double value);
    double checkedPositiveDouble(long double value);
    double checkedPositiveProduct(double left, double right);
    point_t translate(const point_t& point, long double dx, long double dy);
    bounds_t checkedFrameBounds(const rectangle_t& frame);
    void extendBounds(bounds_t& bounds, long double x, long double y) noexcept;
    rectangle_t makeFrame(const bounds_t& bounds);
  }
}

#endif
