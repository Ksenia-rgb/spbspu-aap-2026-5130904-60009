#include <cstddef>
#include <exception>
#include <iostream>
#include <concave.hpp>
#include <demo.hpp>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <shape-operations.hpp>

namespace
{
  void printShapes(Shape* const* shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      printShape(i + 1, *shapes[i]);
    }
    printTotals(totalArea(shapes, count), boundingBox(shapes, count));
  }
}

int main()
{
  const std::size_t count = 3;
  Shape** const shapes = new Shape*[count]();
  int result = 0;
  try
  {
    const rectangle_t rect = {8.0, 4.0, {1.0, 2.0}};
    const double radiusX = 3.0;
    const double radiusY = 2.0;
    const point_t ellipseCenter = {-4.0, 1.0};
    const point_t vertices[] = {{5.0, 0.0}, {9.0, 0.0}, {7.0, 1.0}, {5.0, 4.0}};
    shapes[0] = new Rectangle(rect.width, rect.height, rect.pos);
    shapes[1] = new Ellipse(radiusX, radiusY, ellipseCenter);
    shapes[2] = new Concave(vertices[0], vertices[1], vertices[2], vertices[3]);

    std::cout << "Before scaling:\n";
    printShapes(shapes, count);
    const scaling_t input = readScaling();
    scaleAll(shapes, count, input.anchor, input.factor);
    std::cout << "\nAfter scaling:\n";
    printShapes(shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    result = 1;
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  delete[] shapes;
  return result;
}
