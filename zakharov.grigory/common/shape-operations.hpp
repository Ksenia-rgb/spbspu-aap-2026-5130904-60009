#ifndef SHAPE_OPERATIONS_HPP
#define SHAPE_OPERATIONS_HPP

#include <cstddef>
#include <shape.hpp>

double totalArea(Shape* const* shapes, std::size_t count);
rectangle_t boundingBox(Shape* const* shapes, std::size_t count);
void scaleAround(Shape& shape, point_t anchor, double factor);
void scaleAll(Shape* const* shapes, std::size_t count, point_t anchor, double factor);

#endif
