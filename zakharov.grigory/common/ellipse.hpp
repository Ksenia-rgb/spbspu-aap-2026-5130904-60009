#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include <shape.hpp>

class Ellipse final: public Shape
{
public:
  Ellipse(double radiusX, double radiusY, point_t center);
  Ellipse* clone() const override;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t position) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  double radiusX_;
  double radiusY_;
  point_t center_;
};

#endif
