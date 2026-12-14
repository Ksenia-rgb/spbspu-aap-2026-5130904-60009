#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "shape.hpp"

namespace drugov
{
  void scaleAround(Shape &shape, const point_t &center, double factor);
  rectangle_t joinFrames(const rectangle_t &lhs, const rectangle_t &rhs);
}

#endif
