#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace anokhin
{
  double getTotalArea(const Shape * const * shapes, std::size_t count);
  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t count);
  void scaleAt(Shape & shape, const point_t & p, double k);
  void scaleAll(Shape * const * shapes, std::size_t count, const point_t & p, double k);
}

#endif
