#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <cstddef>
#include "base-types.hpp"

namespace yuzhakov {
  point_t shift(const point_t& point, double dx, double dy);
  point_t scalePoint(const point_t& point, const point_t& center, double ratio);
  void checkRatio(double ratio);
  double cross(const point_t& origin, const point_t& a, const point_t& b);
  double getTriangleArea(const point_t& a, const point_t& b, const point_t& c);
  rectangle_t makeFrame(const point_t& min, const point_t& max);
  point_t getMin(const rectangle_t& frame);
  point_t getMax(const rectangle_t& frame);
  rectangle_t getFrame(const point_t* points, size_t count);
}

#endif
