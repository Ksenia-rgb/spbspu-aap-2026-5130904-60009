#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/shapes/circle.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/square.hpp"

using vezovsky::point_t;
using vezovsky::rectangle_t;
using vezovsky::Shape;

// Ограничивающий прямоугольник сразу для всех фигур
rectangle_t getTotalFrame(const Shape *const *shapes, size_t n)
{
  rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width / 2;
  double right = first.pos.x + first.width / 2;
  double bottom = first.pos.y - first.height / 2;
  double top = first.pos.y + first.height / 2;

  for (size_t i = 1; i < n; i++) {
    rectangle_t r = shapes[i]->getFrameRect();
    double l = r.pos.x - r.width / 2;
    double rr = r.pos.x + r.width / 2;
    double b = r.pos.y - r.height / 2;
    double t = r.pos.y + r.height / 2;
    if (l < left) {
      left = l;
    }
    if (rr > right) {
      right = rr;
    }
    if (b < bottom) {
      bottom = b;
    }
    if (t > top) {
      top = t;
    }
  }
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void printFrame(const rectangle_t &r)
{
  std::cout << "width = " << r.width << ", height = " << r.height;
  std::cout << ", center = (" << r.pos.x << ", " << r.pos.y << ")\n";
}

void printShapes(const Shape *const *shapes, const char *const *names, size_t n)
{
  double total = 0.0;
  for (size_t i = 0; i < n; i++) {
    double area = shapes[i]->getArea();
    total += area;
    std::cout << names[i] << ":\n";
    std::cout << "  area = " << area << "\n";
    std::cout << "  frame: ";
    printFrame(shapes[i]->getFrameRect());
  }
  std::cout << "Total area = " << total << "\n";
  std::cout << "Total frame: ";
  printFrame(getTotalFrame(shapes, n));
}

// Изотропное масштабирование всех фигур относительно точки p
void scaleAll(Shape *const *shapes, size_t n, point_t p, double k)
{
  for (size_t i = 0; i < n; i++) {
    point_t c = shapes[i]->getFrameRect().pos;
    // сначала масштабируем относительно собственного центра
    shapes[i]->scale(k);
    // потом сдвигаем: новый центр = p + (c - p) * k
    double dx = (p.x - c.x) * (1.0 - k);
    double dy = (p.y - c.y) * (1.0 - k);
    shapes[i]->move(dx, dy);
  }
}

int main()
{
  const size_t n = 6;
  Shape *shapes[n] = {nullptr};
  const char *names[n] = {"Rectangle 1", "Rectangle 2", "Circle 1",
                          "Circle 2",    "Square 1",    "Square 2"};

  try {
    shapes[0] = new vezovsky::Rectangle({1.0, -0.3}, 10.0, 20.0);
    shapes[1] = new vezovsky::Rectangle({2.7, -10.5}, 3.0, 0.5);
    shapes[2] = new vezovsky::Circle({0.0, 0.0}, 2.0);
    shapes[3] = new vezovsky::Circle({-5.0, 4.0}, 1.5);
    shapes[4] = new vezovsky::Square({3.0, 3.0}, 4.0);
    shapes[5] = new vezovsky::Square({-2.0, -6.0}, 1.0);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    for (size_t i = 0; i < n; i++) {
      delete shapes[i];
    }
    return 1;
  }

  std::cout << "--- Before scaling ---\n";
  printShapes(shapes, names, n);

  point_t p = {0.0, 0.0};
  double k = 0.0;
  std::cout << "Enter point (x y) and scale factor: ";
  if (!(std::cin >> p.x >> p.y >> k)) {
    std::cerr << "Error: wrong input\n";
    for (size_t i = 0; i < n; i++) {
      delete shapes[i];
    }
    return 1;
  }

  int result = 0;
  try {
    scaleAll(shapes, n, p, k);
    std::cout << "--- After scaling ---\n";
    printShapes(shapes, names, n);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    result = 1;
  }

  for (size_t i = 0; i < n; i++) {
    delete shapes[i];
  }
  return result;
}
