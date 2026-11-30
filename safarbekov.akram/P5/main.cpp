#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/shapes/complexquad.hpp"
#include "../common/shapes/regular.hpp"

namespace
{
  using safarbekov::point_t;
  using safarbekov::rectangle_t;
  using safarbekov::Shape;

  void destroyShapes(Shape ** shapes, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }

  void scaleAboutPoint(Shape * shape, const point_t & p, double k)
  {
    point_t before = shape->getFrameRect().pos;
    shape->move(p);
    point_t after = shape->getFrameRect().pos;
    shape->scale(k);
    shape->move(k * (before.x - after.x), k * (before.y - after.y));
  }

  rectangle_t getTotalFrame(const Shape * const * shapes, size_t size)
  {
    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;
    for (size_t i = 1; i < size; ++i)
    {
      rectangle_t frame = shapes[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width / 2.0);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
      minY = std::min(minY, frame.pos.y - frame.height / 2.0);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
    }
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void printFrame(std::ostream & out, const rectangle_t & frame)
  {
    out << "width = " << frame.width << ", height = " << frame.height;
    out << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")";
  }

  void printShapes(std::ostream & out, const Shape * const * shapes, size_t size)
  {
    double total = 0.0;
    for (size_t i = 0; i < size; ++i)
    {
      double area = shapes[i]->getArea();
      total += area;
      out << "Shape " << i + 1 << ": area = " << area << "; frame: ";
      printFrame(out, shapes[i]->getFrameRect());
      out << "\n";
    }
    out << "Total area = " << total << "\n";
    out << "Total frame: ";
    printFrame(out, getTotalFrame(shapes, size));
    out << "\n";
  }
}

int main()
{
  using namespace safarbekov;

  const size_t size = 4;
  Shape * shapes[size] = {};

  try
  {
    shapes[0] = new Rectangle({1.0, 1.0}, 4.0, 2.0);
    shapes[1] = new Rectangle({-3.0, -2.0}, {-1.0, 0.0});
    shapes[2] = new Complexquad({0.0, 0.0}, {4.0, 4.0}, {4.0, 0.0}, {0.0, 4.0});
    shapes[3] = new Regular({5.0, 5.0}, {5.0, 7.0}, 6);
  }
  catch (const std::exception & e)
  {
    destroyShapes(shapes, size);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  point_t p = {0.0, 0.0};
  double k = 0.0;
  if (!(std::cin >> p.x >> p.y >> k))
  {
    destroyShapes(shapes, size);
    std::cerr << "Error: invalid input\n";
    return 1;
  }
  if (k <= 0.0)
  {
    destroyShapes(shapes, size);
    std::cerr << "Error: scale factor must be positive\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapes(std::cout, shapes, size);

  for (size_t i = 0; i < size; ++i)
  {
    scaleAboutPoint(shapes[i], p, k);
  }

  std::cout << "After scaling:\n";
  printShapes(std::cout, shapes, size);

  destroyShapes(shapes, size);
  return 0;
}
