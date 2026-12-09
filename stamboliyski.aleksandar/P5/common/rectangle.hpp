#pragma once
#include "shape.hpp"
#include "base_types.hpp"

class Rectangle : public Shape
{
private:
  rectangle_t rectangle_;

public:
  explicit Rectangle(double width, double height, double posX, double posY);
  ~Rectangle() override = default;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(double x, double y, int mode) override;
  void scale(double scale) override;
};