#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include <shape.hpp>

struct scaling_t
{
  point_t anchor;
  double factor;
};

scaling_t readScaling();
void printShape(std::size_t number, const Shape& shape);
void printTotals(double area, rectangle_t frame);

#endif
