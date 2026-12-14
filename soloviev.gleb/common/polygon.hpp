#ifndef SOLOVIEV_POLYGON_HPP
#define SOLOVIEV_POLYGON_HPP

#include <cstddef>
#include <shape.hpp>

namespace soloviev {
  class Polygon: public Shape {
  public:
    Polygon(const point_t *pts, std::size_t n);
    Polygon(const Polygon &) = delete;
    Polygon &operator=(const Polygon &) = delete;
    ~Polygon() override;
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    point_t center() const;
    point_t *pts_;
    std::size_t n_;
  };
}

#endif
