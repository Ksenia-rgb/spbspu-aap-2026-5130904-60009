#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include "base-types.hpp"

namespace berezin
{
  namespace detail
  {
    struct bounds_t
    {
      double left;
      double right;
      double bottom;
      double top;
    };

    void checkPoint(const point_t& point);
    void checkPositive(double value, const char* message);
    void checkScaleFactor(double factor);
    double checkedFinite(double value);
    double checkedPositiveResult(double value);
    double checkedPositiveProduct(double left, double right);
    point_t translate(const point_t& point, double dx, double dy);
    bounds_t checkedFrameBounds(const rectangle_t& frame);
    void extendBounds(bounds_t& bounds, double x, double y) noexcept;
    rectangle_t makeFrame(const bounds_t& bounds);
  }
}

#endif
