#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace chugunov {
  class Bubble final: public Shape {
  public:
    Bubble(point_t circle, double radius, point_t pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t circle_;
    double radius_;
    point_t pos_;
  };
}

#endif
