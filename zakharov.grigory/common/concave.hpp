#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include <shape.hpp>

class Concave final: public Shape {
public:
  Concave(point_t first, point_t second, point_t third, point_t fourth);
  Concave* clone() const override;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t position) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  point_t vertices_[4];
  int center_index_;
};

#endif
