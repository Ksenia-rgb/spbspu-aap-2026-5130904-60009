#pragma once
#include "shape.hpp"

class Xquare : public Shape
{
private:
  double side_;
  double posX_;
  double posY_;

public:
  explicit Xquare(double side, double posX, double posY);
  ~Xquare() override = default;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(double x, double y, int mode) override;
  void scale(double scale) override;
};