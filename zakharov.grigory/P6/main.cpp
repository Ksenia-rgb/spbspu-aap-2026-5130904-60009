#include "composite-shape.hpp"
#include <exception>
#include <iostream>
#include <concave.hpp>
#include <demo.hpp>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <shape-operations.hpp>

namespace
{
  CompositeShape makeComposite()
  {
    const rectangle_t rect = {6.0, 2.0, {-3.0, 1.0}};
    const point_t radii = {2.0, 3.0};
    const point_t center = {4.0, 2.0};
    const point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {1.0, 1.0}, {0.0, 4.0}};

    CompositeShape shapes;
    shapes.append(Concave(vertices[0], vertices[1], vertices[2], vertices[3]));
    shapes.preappend(Rectangle(rect.width, rect.height, rect.pos));
    shapes.add(1, Ellipse(radii.x, radii.y, center));
    return shapes;
  }

  void printComposite(const CompositeShape& shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      printShape(i + 1, shapes.at(i));
    }
    printTotals(shapes.getArea(), shapes.getFrameRect());
  }
}

int main()
{
  try
  {
    const CompositeShape original = makeComposite();
    std::cout << "Before scaling:\n";
    printComposite(original);
    const scaling_t input = readScaling();
    CompositeShape scaled(original);
    scaleAround(scaled, input.anchor, input.factor);
    std::cout << "\nAfter scaling:\n";
    printComposite(scaled);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
