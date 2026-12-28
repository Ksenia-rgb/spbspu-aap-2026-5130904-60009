#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "shape.hpp"

namespace berezin
{
  class Triangle final: public Shape
  {
  public:
    Triangle(const point_t& first, const point_t& second, const point_t& third);

    Shape* clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t first_;
    point_t second_;
    point_t third_;

    point_t getCentroid() const noexcept;
  };
}

#endif
