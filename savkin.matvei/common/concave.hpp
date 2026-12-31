#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include <cstddef>
#include "shape.hpp"
namespace savkin
{
  class Concave final: public Shape
  {
  public:
    Concave(const point_t& p1, const point_t& p2, const point_t& p3, const point_t& p4);

    double getArea() const override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* duplicate() const override;

  private:
    point_t p1_;
    point_t p2_;
    point_t p3_;
    point_t p4_;
  };
}

#endif
