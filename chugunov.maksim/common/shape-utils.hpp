#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace chugunov {
  rectangle_t unite(rectangle_t first, rectangle_t second);
  void scaleAbout(Shape &shape, point_t p, double k);
  void printFrame(std::ostream &output, rectangle_t frame);
}

#endif
