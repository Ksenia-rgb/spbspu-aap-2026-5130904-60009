#include "geometry.hpp"
#include <cmath>
#include <stdexcept>

void skakov::checkPoint(const point_t& point)
{
  if (!std::isfinite(point.x) || !std::isfinite(point.y))
  {
    throw std::invalid_argument("point coordinates must be finite");
  }
}

void skakov::checkPositive(double value, const char* message)
{
  if (!std::isfinite(value) || value <= 0.0)
  {
    throw std::invalid_argument(message);
  }
}

void skakov::checkScaleFactor(double factor)
{
  checkPositive(factor, "scale factor must be positive");
}
