// shape.hpp
#ifndef COMMON_SHAPE_HPP
#define COMMON_SHAPE_HPP

#include "base-types.hpp"

namespace mishenko {

class Shape {
public:
    virtual ~Shape() = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t p) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double k) = 0;
    virtual Shape* clone() const = 0;
};

inline Shape::~Shape() {}

} // namespace mishenko

#endif // COMMON_SHAPE_HPP