#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "../common/circle.hpp"
#include "../common/geometry.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"

namespace skakov
{
  constexpr int success_code = 0;
  constexpr int error_code = 1;
  constexpr std::size_t shape_count = 6;
  constexpr double half = 0.5;

  rectangle_t getTotalFrame(const Shape* const* shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - frame.width * half;
    double right = frame.pos.x + frame.width * half;
    double bottom = frame.pos.y - frame.height * half;
    double top = frame.pos.y + frame.height * half;
    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  void printFrame(std::ostream& output, const rectangle_t& frame)
  {
    output << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y;
  }

  void printReport(std::ostream& output, const char* heading, const Shape* const* shapes, std::size_t count)
  {
    output << heading << '\n';
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      output << area << ' ';
      printFrame(output, shapes[i]->getFrameRect());
      output << '\n';
      total_area += area;
    }
    output << "Total: " << total_area << ' ';
    printFrame(output, getTotalFrame(shapes, count));
    output << '\n';
  }

  void readScalingParameters(std::istream& input, point_t& pivot, double& factor)
  {
    if (!(input >> pivot.x >> pivot.y >> factor))
    {
      throw std::invalid_argument("invalid scaling parameters");
    }
    checkPoint(pivot);
    checkScaleFactor(factor);
  }

  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pivot, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      Shape* const shape = shapes[i];
      const point_t before = shape->getFrameRect().pos;
      shape->move(pivot);
      const point_t after = shape->getFrameRect().pos;
      shape->scale(factor);
      shape->move((before.x - after.x) * factor, (before.y - after.y) * factor);
    }
  }

  void runLab(std::istream& input, std::ostream& output)
  {
    constexpr double first_width = 4.0;
    constexpr double first_height = 2.0;
    constexpr point_t first_pos{1.0, 2.0};
    constexpr double second_width = 2.0;
    constexpr double second_height = 2.0;
    constexpr point_t second_pos{0.0, 0.0};
    constexpr double first_radius = 2.0;
    constexpr point_t first_center{5.0, -1.0};
    constexpr double second_radius = 1.0;
    constexpr point_t second_center{3.0, 1.0};
    constexpr point_t first_vertices[]{{-2.0, 1.0}, {2.0, 1.0}, {-1.0, 4.0}};
    constexpr point_t second_vertices[]{{1.0, 0.0}, {3.0, 0.0}, {2.0, 2.0}};

    Rectangle first_rectangle(first_width, first_height, first_pos);
    Circle first_circle(first_radius, first_center);
    Triangle first_triangle(first_vertices[0], first_vertices[1], first_vertices[2]);
    Rectangle second_rectangle(second_width, second_height, second_pos);
    Circle second_circle(second_radius, second_center);
    Triangle second_triangle(second_vertices[0], second_vertices[1], second_vertices[2]);

    Shape* shapes[shape_count]
        = {&first_rectangle, &first_circle, &first_triangle, &second_rectangle, &second_circle, &second_triangle};

    printReport(output, "Before scaling:", shapes, shape_count);

    point_t pivot{0.0, 0.0};
    double factor = 1.0;
    readScalingParameters(input, pivot, factor);
    scaleShapes(shapes, shape_count, pivot, factor);

    printReport(output, "After scaling:", shapes, shape_count);
  }
}

int main()
{
  try
  {
    skakov::runLab(std::cin, std::cout);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return skakov::error_code;
  }
  return skakov::success_code;
}
