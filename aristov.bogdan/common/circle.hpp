#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace aristov
{
  class Circle: public Shape
  {
  public:
    Circle(double radius, const point_t& position);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

  private:
    double radius_;
    point_t position_;
  };
}

#endif
