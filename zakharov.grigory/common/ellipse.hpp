#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include <shape.hpp>

class Ellipse final: public Shape {
public:
  Ellipse(double radius_x, double radius_y, point_t center);
  Ellipse* clone() const override;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t position) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  double radius_x_;
  double radius_y_;
  point_t center_;
};

#endif
