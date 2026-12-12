#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <cstddef>
#include "base-types.hpp"

namespace safarbekov
{
  namespace validation
  {
    void checkFinite(double value, const char* message);
    void checkPositive(double value, const char* message);
    void checkPoint(const point_t& point);
    void checkScaleFactor(double factor);
    void checkVertexCount(std::size_t count);
    void checkFrame(const rectangle_t& frame);
  }
}

#endif
