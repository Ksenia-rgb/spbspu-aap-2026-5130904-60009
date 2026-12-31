#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace zybtsev
{
  class Ring: public Shape
  {
  public:
    Ring(point_t pos, double outer_radius, double inner_radius);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    Ring* clone() const override;

  private:
    double outer_radius_;
    double inner_radius_;
    point_t pos_;
  };
}

#endif
