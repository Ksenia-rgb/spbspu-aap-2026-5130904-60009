#include "validation.hpp"
#include <cmath>
#include <stdexcept>

void safarbekov::validation::checkFinite(double value, const char* message)
{
  if (!std::isfinite(value))
  {
    throw std::invalid_argument(message);
  }
}

void safarbekov::validation::checkPositive(double value, const char* message)
{
  if (!std::isfinite(value) || !(value > 0.0))
  {
    throw std::invalid_argument(message);
  }
}

void safarbekov::validation::checkPoint(const point_t& point)
{
  checkFinite(point.x, "point coordinates must be finite");
  checkFinite(point.y, "point coordinates must be finite");
}

void safarbekov::validation::checkScaleFactor(double factor)
{
  checkPositive(factor, "scale factor must be finite and positive");
}

void safarbekov::validation::checkVertexCount(std::size_t count)
{
  if (count < 3)
  {
    throw std::invalid_argument("number of vertices must be at least 3");
  }
}

void safarbekov::validation::checkFrame(const rectangle_t& frame)
{
  checkPoint(frame.pos);
  checkPositive(frame.width, "frame width must be finite and positive");
  checkPositive(frame.height, "frame height must be finite and positive");
  const double half_width = frame.width / 2;
  const double half_height = frame.height / 2;
  const bool edges_finite = std::isfinite(frame.pos.x - half_width) && std::isfinite(frame.pos.x + half_width)
      && std::isfinite(frame.pos.y - half_height) && std::isfinite(frame.pos.y + half_height);
  if (!edges_finite || !std::isfinite(frame.width * frame.height))
  {
    throw std::range_error("shape is too large");
  }
}
