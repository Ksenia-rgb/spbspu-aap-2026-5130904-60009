#ifndef POLYGON_HPP
#define POLYGON_HPP

#include "shape.hpp"
namespace savkin
{
  class Polygon final: public Shape
  {
  public:
    Polygon(const point_t* points, size_t count);

    double getArea() const override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* duplicate() const override;

  private:
    size_t count_;
    const point_t* points_;
    point_t getCenter() const;
  };
}

#endif
