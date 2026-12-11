#include "shape-utils.hpp"
#include <cmath>
#include <stdexcept>
#include "validation.hpp"

namespace anokhin
{
  double getTotalArea(const Shape * const * shapes, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    requireFinite(total, "Total area is too large");
    return total;
  }

  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("Cannot build frame rectangle of an empty set");
    }
    double left = 0.0;
    double right = 0.0;
    double bottom = 0.0;
    double top = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      rectangle_t frame = shapes[i]->getFrameRect();
      double l = frame.pos.x - frame.width / 2.0;
      double r = frame.pos.x + frame.width / 2.0;
      double b = frame.pos.y - frame.height / 2.0;
      double t = frame.pos.y + frame.height / 2.0;
      if (i == 0)
      {
        left = l;
        right = r;
        bottom = b;
        top = t;
      }
      else
      {
        left = std::fmin(left, l);
        right = std::fmax(right, r);
        bottom = std::fmin(bottom, b);
        top = std::fmax(top, t);
      }
    }
    rectangle_t total{right - left, top - bottom, point_t{(left + right) / 2.0, (bottom + top) / 2.0}};
    requireFinite(total.width, "Total frame rectangle is too large");
    requireFinite(total.height, "Total frame rectangle is too large");
    return total;
  }

  void scaleAt(Shape & shape, const point_t & p, double k)
  {
    requirePoint(p, "Scale point must be finite");
    requirePositive(k, "Scale factor must be positive");
    point_t before = shape.getFrameRect().pos;
    shape.move(p);
    point_t after = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move(k * (before.x - after.x), k * (before.y - after.y));
  }

  void scaleAll(Shape * const * shapes, std::size_t count, const point_t & p, double k)
  {
    requirePoint(p, "Scale point must be finite");
    requirePositive(k, "Scale factor must be positive");
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAt(*shapes[i], p, k);
    }
  }
}
