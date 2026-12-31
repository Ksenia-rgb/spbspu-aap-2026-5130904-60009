#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace zybtsev
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(point_t pos, double a, double b);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    Ellipse* clone() const override;

  private:
    double a_;
    double b_;
    point_t pos_;
  };
}

#endif
