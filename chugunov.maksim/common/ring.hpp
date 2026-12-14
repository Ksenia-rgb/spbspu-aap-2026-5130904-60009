#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace chugunov {
  class Ring final: public Shape {
  public:
    Ring(point_t pos, double outer, double inner);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t pos_;
    double outer_;
    double inner_;
  };
}

#endif
