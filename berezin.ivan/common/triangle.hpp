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
    struct coordinates_t
    {
      long double x;
      long double y;
    };

    coordinates_t anchor_;
    coordinates_t first_edge_;
    coordinates_t second_edge_;

    long double calculateArea() const noexcept;
    coordinates_t getCentroidOffset() const noexcept;
    rectangle_t makeFrameAt(const coordinates_t& anchor) const;
    void moveAnchor(const coordinates_t& anchor);
    void checkGeometry() const;
  };
}

#endif
