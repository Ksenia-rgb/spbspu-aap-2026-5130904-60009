#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace zybtsev
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t pos, double width, double height);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    Rectangle* clone() const override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
