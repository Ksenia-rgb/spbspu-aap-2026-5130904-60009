#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace berezin
{
  class Rectangle final: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t& pos);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double width_;
    double height_;
    point_t pos_;
  };
}

#endif
