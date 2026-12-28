#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace drugov
{
  class Xquare: public Shape
  {
  public:
    Xquare(const point_t &pos, double side);

    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double side_;
  };
}

#endif
