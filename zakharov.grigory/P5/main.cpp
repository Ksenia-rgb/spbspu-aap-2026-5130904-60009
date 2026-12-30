#include "concave.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
  constexpr double TWO = 2.0;
}

namespace {
  void scaleAround(Shape* const* shapes, int count, point_t anchor, double factor)
  {
    for (int i = 0; i < count; ++i) {
      Shape& shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      shape.move(anchor);
      const point_t afterMove = shape.getFrameRect().pos;
      shape.scale(factor);
      shape.move((before.x - afterMove.x) * factor, (before.y - afterMove.y) * factor);
    }
  }

  void printShapes(Shape* const* shapes, int count)
  {
    double total_area = 0.0;
    bool first = true;
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;

    for (int i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;
      const double left = frame.pos.x - frame.width / TWO;
      const double right = frame.pos.x + frame.width / TWO;
      const double bottom = frame.pos.y - frame.height / TWO;
      const double top = frame.pos.y + frame.height / TWO;
      if (first) {
        min_x = left;
        max_x = right;
        min_y = bottom;
        max_y = top;
        first = false;
      } else {
        min_x = std::min(min_x, left);
        max_x = std::max(max_x, right);
        min_y = std::min(min_y, bottom);
        max_y = std::max(max_y, top);
      }
      std::cout << "Figure " << i + 1 << ": area = " << area << ", frame = (width " << frame.width << ", height "
                << frame.height << ", center (" << frame.pos.x << ", " << frame.pos.y << "))\n";
    }
    std::cout << "Total area = " << total_area << '\n';
    std::cout << "Overall frame = (width " << max_x - min_x << ", height " << max_y - min_y << ", center ("
              << (min_x + max_x) / TWO << ", " << (min_y + max_y) / TWO << "))\n";
  }
}

int main()
{
  const int precision = 8;
  std::cout << std::setprecision(precision);
  const int count = 3;
  Shape** const shapes = new Shape*[count]();
  int result = 0;
  try {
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
    std::cout << "Enter anchor point x y and scale factor: ";
    point_t anchor{};
    double factor = 0.0;
    if (!(std::cin >> anchor.x >> anchor.y >> factor) || !std::isfinite(anchor.x) || !std::isfinite(anchor.y)
        || !std::isfinite(factor) || factor <= 0.0) {
      throw std::invalid_argument("Expected finite coordinates and a positive scale factor");
    }
    scaleAround(shapes, count, anchor, factor);
    std::cout << "\nAfter scaling:\n";
    printShapes(shapes, count);
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    result = 1;
  }
  for (int i = 0; i < count; ++i) {
    delete shapes[i];
  }
  delete[] shapes;
  return result;
}
