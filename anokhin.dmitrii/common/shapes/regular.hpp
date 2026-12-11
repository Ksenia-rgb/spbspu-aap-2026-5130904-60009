#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <cstddef>
#include "../shape.hpp"

namespace anokhin
{
  class Regular: public Shape
  {
  public:
    Regular(const point_t & center, std::size_t count, double radius);
    Regular(const point_t & center, const point_t & vertex, std::size_t count);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    std::ostream & serialize(std::ostream & os) const noexcept override;

  private:
    Regular(const point_t & center, std::size_t count, double radius, double angle);
    
    point_t center_;
    std::size_t count_;
    double radius_;
    double angle_;
  };
}

#endif
