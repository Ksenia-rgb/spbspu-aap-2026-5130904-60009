#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace aristov
{
  class Xquare: public Shape
  {
  public:
    Xquare(double diagonal, const point_t& position);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

  private:
    double diagonal_;
    point_t position_;
  };
}

#endif
