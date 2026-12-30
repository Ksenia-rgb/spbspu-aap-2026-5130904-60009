#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"
namespace stamboliyski
{
  class Rubber: public Shape
  {
  private:
    double inn_circ_rad_;
    double out_circ_rad_;
    double inn_circ_posX_;
    double inn_circ_posY_;
    double out_circ_posX_;
    double out_circ_posY_;

  public:
    explicit Rubber(double in_c_rad, double out_c_rad, double in_c_pX, double in_c_pY, double out_c_pX, double out_c_pY);
    ~Rubber() override = default;
    Shape *clone() const;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double x, double y, int mode) override;
    void scale(double scale) override;
  };
}

#endif
