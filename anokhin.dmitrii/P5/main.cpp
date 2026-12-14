#include <cstddef>
#include <exception>
#include <iostream>
#include "../../common/base-types.hpp"
#include "../../common/rectangle.hpp"
#include "../../common/regular.hpp"
#include "../../common/shape-utils.hpp"
#include "../../common/shape.hpp"
#include "../../common/square.hpp"

namespace anokhin
{
  const std::size_t shapeCount = 5;
  const int exitSuccess = 0;
  const int exitError = 1;

  void createShapes(Shape ** shapes)
  {
    shapes[0] = new Rectangle(point_t{0.0, 0.0}, 4.0, 2.0);
    shapes[1] = new Rectangle(point_t{5.0, 5.0}, point_t{9.0, 8.0});
    shapes[2] = new Square(point_t{-3.0, 2.0}, 3.0);
    shapes[3] = new Regular(point_t{10.0, 0.0}, 6, 2.0);
    shapes[4] = new Regular(point_t{0.0, -6.0}, point_t{0.0, -4.0}, 3);
  }

  void freeShapes(Shape ** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }

  void printFrame(std::ostream & out, const rectangle_t & frame)
  {
    out << "width=" << frame.width << " height=" << frame.height
        << " center=(" << frame.pos.x << ", " << frame.pos.y << ")";
  }

  void printShapes(std::ostream & out, const Shape * const * shapes, std::size_t count, const char * title)
  {
    out << title << '\n';
    for (std::size_t i = 0; i < count; ++i)
    {
      out << shapes[i]->serialize(out) << '\n';
    }
    out << "Total area: " << getTotalArea(shapes, count) << '\n';
    out << "Total frame: ";
    printFrame(out, getTotalFrameRect(shapes, count));
    out << '\n';
  }

  int runDemo(Shape ** shapes, std::size_t count)
  {
    point_t p{0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter scaling point (x y) and scale factor: ";
    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return exitError;
    }
    printShapes(std::cout, shapes, count, "Before scaling:");
    scaleAll(shapes, count, p, k);
    printShapes(std::cout, shapes, count, "After scaling:");
    return exitSuccess;
  }
}

int main()
{
  anokhin::Shape * shapes[anokhin::shapeCount] = {};
  int code = anokhin::exitSuccess;
  try
  {
    anokhin::createShapes(shapes);
    code = anokhin::runDemo(shapes, anokhin::shapeCount);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    code = anokhin::exitError;
  }
  anokhin::freeShapes(shapes, anokhin::shapeCount);
  return code;
}
