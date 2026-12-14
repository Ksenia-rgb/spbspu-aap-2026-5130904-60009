#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "shape.hpp"

namespace yuzhakov
{
  class CompositeShape;
  double getTotalArea(const Shape* const* shapes, size_t count);
  double getTotalArea(const CompositeShape& shapes);
  rectangle_t getTotalFrame(const Shape* const* shapes, size_t count);
  rectangle_t getTotalFrame(const CompositeShape& shapes);
  void scaleAt(Shape& shape, const point_t& point, double ratio);
  void scaleAll(Shape* const* shapes, size_t count, const point_t& point, double ratio);
  void scaleAll(CompositeShape& shapes, const point_t& point, double ratio);
  std::ostream& printFrame(std::ostream& out, const rectangle_t& frame);
  std::ostream& printShapes(std::ostream& out, const Shape* const* shapes, size_t count);
  std::ostream& printShapes(std::ostream& out, const CompositeShape& shapes);
}

#endif
