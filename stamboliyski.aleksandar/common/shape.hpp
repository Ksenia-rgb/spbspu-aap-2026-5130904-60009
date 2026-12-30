#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base_types.hpp"

namespace stamboliyski
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual Shape *clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(double x, double y, int mode) = 0;
    virtual void scale(double scale) = 0;

  protected:
    Shape() = default;
  };
}

#endif
