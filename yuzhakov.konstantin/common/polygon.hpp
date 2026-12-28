#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>
#include "shape.hpp"

namespace yuzhakov
{
  class Polygon: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(Polygon&& other) noexcept;
    Polygon(const point_t* points, size_t count);
    ~Polygon() override;
    Polygon& operator=(const Polygon& other);
    Polygon& operator=(Polygon&& other) noexcept;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double ratio) override;
    Shape* clone() const override;

  private:
    point_t* points_;
    size_t size_;
    double getSignedArea() const;
    point_t getCenter() const;
    void swap(Polygon& other) noexcept;
  };
}

#endif
