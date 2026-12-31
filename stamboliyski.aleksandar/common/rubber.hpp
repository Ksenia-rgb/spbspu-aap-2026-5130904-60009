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
    double inn_circ_posx_;
    double inn_circ_posy_;
    double out_circ_posx_;
    double out_circ_posy_;
    static constexpr double pi = 3.1415;

  public:
    explicit Rubber(double ic_rad, double oc_rad, double ic_px, double ic_py, double oc_px, double oc_py);
    ~Rubber() override = default;
    Shape *clone() const;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double x, double y, int mode) override;
    void scale(double scale) override;
  };
}

#endif
