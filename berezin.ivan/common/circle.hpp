#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace berezin
{
  class Circle final: public Shape
  {
  public:
    Circle(double radius, const point_t& pos);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double radius_;
    point_t pos_;

    static double checkedArea(double radius);
  };
}

#endif
