#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/complexquad.hpp"
#include "../common/composite-shape.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"

int main()
{
  using namespace yuzhakov;
  const int inputError = 1;
  const int programError = 2;
  const point_t rectangleMin1{1.0, 1.0};
  const point_t rectangleMax1{5.0, 3.0};
  const point_t rectangleMin2{-3.0, -4.0};
  const point_t rectangleMax2{-1.0, 2.0};
  const point_t polygonPoints1[] = {{0.0, 0.0}, {4.0, 0.0}, {5.0, 3.0}, {2.0, 5.0}, {-1.0, 3.0}};
  const point_t polygonPoints2[] = {{-6.0, -2.0}, {-2.0, -2.0}, {-2.0, 2.0}, {-4.0, 0.0}, {-6.0, 2.0}};
  const size_t polygonSize1 = sizeof(polygonPoints1) / sizeof(polygonPoints1[0]);
  const size_t polygonSize2 = sizeof(polygonPoints2) / sizeof(polygonPoints2[0]);
  const point_t quadA1{0.0, 0.0};
  const point_t quadB1{4.0, 4.0};
  const point_t quadC1{0.0, 4.0};
  const point_t quadD1{4.0, 0.0};
  const point_t quadA2{-2.0, -6.0};
  const point_t quadB2{2.0, -2.0};
  const point_t quadC2{-2.0, -2.0};
  const point_t quadD2{4.0, -8.0};
  try
  {
    CompositeShape shapes;
    shapes.append(Rectangle(rectangleMin1, rectangleMax1));
    shapes.append(Polygon(polygonPoints1, polygonSize1));
    shapes.append(Complexquad(quadA1, quadB1, quadC1, quadD1));
    shapes.preappend(Rectangle(rectangleMin2, rectangleMax2));
    shapes.add(2, Polygon(polygonPoints2, polygonSize2));
    shapes.add(shapes.size(), Complexquad(quadA2, quadB2, quadC2, quadD2));
    printShapes(std::cout, shapes);
    point_t point{0.0, 0.0};
    double ratio = 0.0;
    if (!(std::cin >> point.x >> point.y >> ratio))
    {
      std::cerr << "Error: bad input\n";
      return inputError;
    }
    if (!(ratio > 0.0))
    {
      std::cerr << "Error: bad scale ratio\n";
      return inputError;
    }
    scaleAll(shapes, point, ratio);
    printShapes(std::cout, shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error:  " << e.what() << '\n';
    return programError;
  }
}
