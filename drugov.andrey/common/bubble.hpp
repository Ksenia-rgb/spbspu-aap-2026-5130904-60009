#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace drugov
{
  class Bubble: public Shape
  {
  public:
    Bubble(const point_t &pos, const point_t &circle_center, double radius);

    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    point_t circle_center_;
    double radius_;
  };
}

#endif
