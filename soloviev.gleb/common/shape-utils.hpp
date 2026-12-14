#ifndef SOLOVIEV_SHAPE_UTILS_HPP
#define SOLOVIEV_SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include <shape.hpp>

namespace soloviev {
  void scaleAll(Shape *const *shapes, std::size_t n, const point_t &pos, double k);
  rectangle_t totalFrame(const Shape *const *shapes, std::size_t n);
  void printShapes(std::ostream &out, const Shape *const *shapes, std::size_t n);
}

#endif
