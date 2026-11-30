#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <cstddef>
#include "..common/shape.hpp"

namespace safarbekov
{
  class Regular: public Shape
  {
  public:
    Regular(const point_t & center, const point_t & vertex, size_t count);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    point_t vertex_;
    size_t count_;
    double getRadius() const;
  };
}

#endif
