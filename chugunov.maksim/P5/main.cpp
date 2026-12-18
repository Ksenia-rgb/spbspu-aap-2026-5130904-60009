#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace chugunov {
  const size_t SHAPES_COUNT = 3;
  const int ERROR_CODE = 1;

  rectangle_t getTotalFrame(const Shape *const *shapes, size_t count)
  {
    rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2.0;
    double right = first.pos.x + first.width / 2.0;
    double bottom = first.pos.y - first.height / 2.0;
    double top = first.pos.y + first.height / 2.0;
    for (size_t i = 1; i < count; ++i) {
      rectangle_t const frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2.0);
      right = std::max(right, frame.pos.x + frame.width / 2.0);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2.0);
      top = std::max(top, frame.pos.y + frame.height / 2.0);
    }
    return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
  }

  void printFrame(std::ostream &output, rectangle_t frame)
  {
    output << "width = " << frame.width << "height = " << frame.height;
    output << "center = (" << frame.pos.x << " " << frame.pos.y << ")\n";
  }

  void printInfo(std::ostream &output, const Shape *const *shapes, const char *const *names, size_t count)
  {
    double total = 0.0;
    for (size_t i = 0; i < count; ++i) {
      double const area = shapes[i]->getArea();
      total += area;
      output << names[i] << "area = " << area << "frame = ";
      printFrame(output, shapes[i]->getFrameRect());
    }
    output << "total area = " << total << '\n';
    output << "total frame = ";
    printFrame(output, getTotalFrame(shapes, count));
  }

  void scaleAbout(Shape *const *shapes, size_t count, point_t p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale need to be pos");
    }
    for (size_t i = 0; i < count; ++i) {
      point_t const before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      point_t const after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(k);
      shapes[i]->move(k * (before.x - after.x), k * (before.y - after.y));
    }
  }
}

int main()
{
  using namespace chugunov;

  point_t scalePoint = {0.0, 0.0};
  double k = 0.0;
  std::cout << "enter x y and scale:";
  if (!(std::cin >> scalePoint.x >> scalePoint.y >> k)) {
    std::cerr << "error input\n";
    return ERROR_CODE;
  }
  if (k <= 0.0) {
    std::cerr << "scale need to be pos\n";
    return ERROR_CODE;
  }

  try {
    Rectangle rectangle({1.0, 2.0}, 4.0, 2.0);
    Bubble bubble({5.0, 5.0}, 3.0, {6.0, 4.0});
    Ring ring({-3.0, 0.0}, 5.0, 2.0);
    Shape *const shapes[SHAPES_COUNT] = {&rectangle, &bubble, &ring};
    const char *const names[SHAPES_COUNT] = {"Rectangle", "Bubble", "Ring"};

    std::cout << "before scaling:\n";
    printInfo(std::cout, shapes, names, SHAPES_COUNT);
    scaleAbout(shapes, SHAPES_COUNT, scalePoint, k);
    std::cout << "after scaling:\n";
    printInfo(std::cout, shapes, names, SHAPES_COUNT);
  } catch (const std::invalid_argument &e) {
    std::cerr << e.what() << '\n';
    return ERROR_CODE;
  }
  return 0;
}
