#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include "base-types.hpp"

namespace skakov {
  void checkPoint(const point_t& point);
  void checkPositive(double value, const char* message);
  void checkScaleFactor(double factor);
}

#endif
