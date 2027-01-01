#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace chugunov {
  namespace {
    constexpr double HALF = 0.5;

    constexpr double RECTANGLE_X = 1.0;
    constexpr double RECTANGLE_Y = 2.0;
    constexpr double RECTANGLE_WIDTH = 4.0;
    constexpr double RECTANGLE_HEIGHT = 2.0;

    constexpr double BUBBLE_CIRCLE_X = 5.0;
    constexpr double BUBBLE_CIRCLE_Y = 5.0;
    constexpr double BUBBLE_RADIUS = 3.0;
    constexpr double BUBBLE_CENTER_X = 6.0;
    constexpr double BUBBLE_CENTER_Y = 4.0;

    constexpr double RING_X = -3.0;
    constexpr double RING_Y = 0.0;
    constexpr double RING_OUTER_RADIUS = 5.0;
    constexpr double RING_INNER_RADIUS = 2.0;
  }

  constexpr std::size_t SHAPES_COUNT = 3;
  constexpr int ERROR_CODE = 1;

  rectangle_t getTotalFrame(const Shape *const *const shapes, std::size_t count)
  {
    rectangle_t const first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * HALF;
    double right = first.pos.x + first.width * HALF;
    double bottom = first.pos.y - first.height * HALF;
    double top = first.pos.y + first.height * HALF;
    for (std::size_t i = 1; i < count; ++i) {
      rectangle_t const frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * HALF);
      right = std::max(right, frame.pos.x + frame.width * HALF);
      bottom = std::min(bottom, frame.pos.y - frame.height * HALF);
      top = std::max(top, frame.pos.y + frame.height * HALF);
    }
    return {right - left, top - bottom, {(left + right) * HALF, (bottom + top) * HALF}};
  }

  void printFrame(std::ostream &output, rectangle_t frame)
  {
    output << "width = " << frame.width << "height = " << frame.height;
    output << "center = (" << frame.pos.x << " " << frame.pos.y << ")\n";
  }

  void printInfo(
      std::ostream &output, const Shape *const *const shapes, const char *const *const names, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      double const area = shapes[i]->getArea();
      total += area;
      output << names[i] << "area = " << area << "frame = ";
      printFrame(output, shapes[i]->getFrameRect());
    }
    output << "total area = " << total << '\n';
    output << "total frame = ";
    printFrame(output, getTotalFrame(shapes, count));
  }

  void scaleAbout(Shape *const *const shapes, std::size_t count, point_t p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale need to be pos");
    }
    for (std::size_t i = 0; i < count; ++i) {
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

  point_t scale_point = {0.0, 0.0};
  double k = 0.0;
  std::cout << "enter x y and scale:";
  if (!(std::cin >> scale_point.x >> scale_point.y >> k)) {
    std::cerr << "error input\n";
    return ERROR_CODE;
  }
  if (k <= 0.0) {
    std::cerr << "scale need to be pos\n";
    return ERROR_CODE;
  }

  try {
    Rectangle rectangle({RECTANGLE_X, RECTANGLE_Y}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
    Bubble bubble({BUBBLE_CIRCLE_X, BUBBLE_CIRCLE_Y}, BUBBLE_RADIUS, {BUBBLE_CENTER_X, BUBBLE_CENTER_Y});
    Ring ring({RING_X, RING_Y}, RING_OUTER_RADIUS, RING_INNER_RADIUS);
    Shape *const shapes[SHAPES_COUNT] = {&rectangle, &bubble, &ring};
    const char *const names[SHAPES_COUNT] = {"Rectangle", "Bubble", "Ring"};

    std::cout << "before scaling:\n";
    printInfo(std::cout, shapes, names, SHAPES_COUNT);
    scaleAbout(shapes, SHAPES_COUNT, scale_point, k);
    std::cout << "after scaling:\n";
    printInfo(std::cout, shapes, names, SHAPES_COUNT);
  } catch (const std::invalid_argument &e) {
    std::cerr << e.what() << '\n';
    return ERROR_CODE;
  }
  return 0;
}
