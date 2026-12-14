#ifndef SOLOVIEV_RECTANGLE_HPP
#define SOLOVIEV_RECTANGLE_HPP

#include <shape.hpp>

namespace soloviev {
  class Rectangle: public Shape {
  public:
    Rectangle(double width, double height, const point_t &pos);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    rectangle_t rect_;
  };
}

#endif
