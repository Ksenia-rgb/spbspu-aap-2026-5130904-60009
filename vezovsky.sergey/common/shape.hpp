#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace vezovsky {

  class Shape {
  public:
    virtual ~Shape() = default;

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    // перемещение центра в точку
    virtual void move(point_t p) = 0;
    // перемещение со смещением по осям
    virtual void move(double dx, double dy) = 0;
    // масштабирование относительно центра фигуры (только коэффициент)
    virtual void scale(double k) = 0;
  };

}

#endif
