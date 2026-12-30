#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace stamboliyski
{
  class Xquare: public Shape
  {
  private:
    double side_;
    double pos_x_;
    double pos_y_;

  public:
    explicit Xquare(double side, double pos_x, double pos_y);
    ~Xquare() override = default;
    Shape *clone() const;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double x, double y, int mode) override;
    void scale(double scale) override;
  };
}

#endif
