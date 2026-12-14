#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "../shape.hpp"

namespace anokhin
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t & center, double width, double height);
    Rectangle(const point_t & bottomLeft, const point_t & topRight);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    std::ostream & serialize(std::ostream & os) const noexcept override;

  private:
    rectangle_t rect_;
  };
}

#endif
