#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"
#include "base_types.hpp"

namespace stamboliyski
{
  class Rectangle: public Shape
  {
  private:
    rectangle_t rectangle_;

  public:
    explicit Rectangle(double width, double height, double pos_x, double pos_y);
    ~Rectangle() override = default;
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double x, double y, int mode) override;
    void scale(double scale) override;
  };
}

#endif
