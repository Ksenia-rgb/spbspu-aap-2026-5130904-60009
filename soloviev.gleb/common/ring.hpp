#ifndef SOLOVIEV_RING_HPP
#define SOLOVIEV_RING_HPP

#include <shape.hpp>

namespace soloviev {
  class Ring: public Shape {
  public:
    Ring(double outer, double inner, const point_t &pos);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    double outer_;
    double inner_;
    point_t pos_;
  };
}

#endif
