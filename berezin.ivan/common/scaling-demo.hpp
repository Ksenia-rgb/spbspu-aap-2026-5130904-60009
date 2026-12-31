#ifndef SCALING_DEMO_HPP
#define SCALING_DEMO_HPP

#include <cstddef>
#include <iosfwd>
#include "circle.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

namespace berezin
{
  constexpr std::size_t shape_count = 6;
  using shape_array_t = Shape* [shape_count];
  using demo_func_t = void (*)(std::istream&, std::ostream&);

  struct demo_shapes_t
  {
    Rectangle rectangle;
    Circle circle;
    Triangle triangle;
    Rectangle second_rectangle;
    Circle second_circle;
    Triangle second_triangle;
  };

  demo_shapes_t makeDemoShapes();
  void demonstrateScaling(std::istream& input, std::ostream& output, const shape_array_t& shapes);
  int runDemo(demo_func_t demo);
}

#endif
