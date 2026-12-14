#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape-utils.hpp"
#include "shape.hpp"

namespace chugunov {
  const size_t SHAPES_COUNT = 3;
  const int ERROR_CODE = 1;

  void printInfo(std::ostream &output, const Shape *const *shapes, const char *const *names, size_t count)
  {
    double total = 0.0;
    rectangle_t totalFrame = shapes[0]->getFrameRect();
    for (size_t i = 0; i < count; ++i) {
      double const area = shapes[i]->getArea();
      total += area;
      rectangle_t const frame = shapes[i]->getFrameRect();
      totalFrame = unite(totalFrame, frame);
      output << names[i] << ": area = " << area << "; frame: ";
      printFrame(output, frame);
    }
    output << "total area = " << total << '\n';
    output << "total frame: ";
    printFrame(output, totalFrame);
  }

  void scaleAll(Shape *const *shapes, size_t count, point_t p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale factor must be positive");
    }
    for (size_t i = 0; i < count; ++i) {
      scaleAbout(*shapes[i], p, k);
    }
  }
}

int main()
{
  using namespace chugunov;

  point_t scalePoint = {0.0, 0.0};
  double k = 0.0;
  std::cout << "Enter x y and scale factor: ";
  if (!(std::cin >> scalePoint.x >> scalePoint.y >> k)) {
    std::cerr << "invalid input\n";
    return ERROR_CODE;
  }
  if (k <= 0.0) {
    std::cerr << "scale factor must be positive\n";
    return ERROR_CODE;
  }

  try {
    Rectangle rectangle({1.0, 2.0}, 4.0, 2.0);
    Bubble bubble({5.0, 5.0}, 3.0, {6.0, 4.0});
    Ring ring({-3.0, 0.0}, 5.0, 2.0);
    Shape *const shapes[SHAPES_COUNT] = {&rectangle, &bubble, &ring};
    const char *const names[SHAPES_COUNT] = {"Rectangle", "Bubble", "Ring"};

    std::cout << "Before scaling:\n";
    printInfo(std::cout, shapes, names, SHAPES_COUNT);
    scaleAll(shapes, SHAPES_COUNT, scalePoint, k);
    std::cout << "After scaling:\n";
    printInfo(std::cout, shapes, names, SHAPES_COUNT);
  } catch (const std::invalid_argument &e) {
    std::cerr << e.what() << '\n';
    return ERROR_CODE;
  }
  return 0;
}}
