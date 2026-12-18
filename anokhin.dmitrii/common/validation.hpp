#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <cmath>
#include <stdexcept>
#include "base-types.hpp"

namespace anokhin
{
  inline void requireFinite(double value, const char * message)
  {
    if (!std::isfinite(value))
    {
      throw std::invalid_argument(message);
    }
  }

  inline void requirePositive(double value, const char * message)
  {
    if (!std::isfinite(value) || value <= 0.0)
    {
      throw std::invalid_argument(message);
    }
  }

  inline void requirePoint(const point_t & p, const char * message)
  {
    requireFinite(p.x, message);
    requireFinite(p.y, message);
  }
}

#endif
