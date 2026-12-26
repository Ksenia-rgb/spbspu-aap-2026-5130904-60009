#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "shape.hpp"
namespace savkin
{
  class Polygon final: public Shape
  {
  public:
    Polygon(point_t* points, size_t count);

    double getArea() const override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* duplicate() const override;

  private:

    point_t* points_;
    size_t count_;
    point_t getCenter() const;
  };
}

#endif
