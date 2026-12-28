#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace yuzhakov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t& min, const point_t& max);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double ratio) override;
    Shape* clone() const override;

  private:
    point_t min_;
    point_t max_;
  };
}

#endif
