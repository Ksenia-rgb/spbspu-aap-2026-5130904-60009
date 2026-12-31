#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/circle.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace aristov
{
  namespace
  {
    constexpr double half = 0.5;
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr double rectangle_x = 1.0;
    constexpr double rectangle_y = 2.0;
    constexpr double xquare_diagonal = 3.0;
    constexpr double xquare_x = 4.0;
    constexpr double xquare_y = 3.0;
    constexpr double circle_radius = 2.0;
    constexpr double circle_x = -2.0;
    constexpr double circle_y = 1.0;
    constexpr std::size_t shape_count = 3;
    constexpr int error_code = 1;
  }

  void printShapes(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;

    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();

      total_area += area;

      const double left = frame.pos.x - frame.width * half;
      const double right = frame.pos.x + frame.width * half;
      const double bottom = frame.pos.y - frame.height * half;
      const double top = frame.pos.y + frame.height * half;

      if (i == 0)
      {
        min_x = left;
        max_x = right;
        min_y = bottom;
        max_y = top;
      }
      else
      {
        min_x = std::min(min_x, left);
        max_x = std::max(max_x, right);
        min_y = std::min(min_y, bottom);
        max_y = std::max(max_y, top);
      }

      std::cout << "Shape " << i + 1 << " area: " << area << '\n';
      std::cout << "Frame rectangle: " << frame.width << " x " << frame.height << ", center: (" << frame.pos.x << ", "
                << frame.pos.y << ")\n";
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Common frame rectangle: " << max_x - min_x << " x " << max_y - min_y << ", center: ("
              << (min_x + max_x) * half << ", " << (min_y + max_y) * half << ")\n";
  }

  void scaleAroundPoint(Shape& shape, const point_t& point, double coefficient)
  {
    const rectangle_t frame = shape.getFrameRect();
    const point_t old_position = frame.pos;

    shape.move(point);
    shape.scale(coefficient);

    const point_t new_position
        = {point.x + (old_position.x - point.x) * coefficient, point.y + (old_position.y - point.y) * coefficient};

    shape.move(new_position);
  }

  int run()
  {
    try
    {
      Rectangle rectangle(rectangle_width, rectangle_height, {rectangle_x, rectangle_y});
      Xquare xquare(xquare_diagonal, {xquare_x, xquare_y});
      Circle circle(circle_radius, {circle_x, circle_y});

      Shape* const shapes[shape_count] = {&rectangle, &xquare, &circle};

      std::cout << std::fixed << std::setprecision(2);

      std::cout << "Before scaling:\n";
      printShapes(shapes, shape_count);

      point_t point = {};
      double coefficient = 0.0;

      std::cout << "\nEnter scaling point coordinates (x y): ";

      if (!(std::cin >> point.x >> point.y))
      {
        std::cerr << "Invalid point coordinates\n";
        return error_code;
      }

      std::cout << "Enter scaling coefficient: ";

      if (!(std::cin >> coefficient) || !std::isfinite(coefficient) || coefficient <= 0.0)
      {
        std::cerr << "Invalid scaling coefficient\n";
        return error_code;
      }

      if (!std::isfinite(point.x) || !std::isfinite(point.y))
      {
        std::cerr << "Invalid point coordinates\n";
        return error_code;
      }

      for (Shape* const shape : shapes)
      {
        scaleAroundPoint(*shape, point, coefficient);
      }

      std::cout << "\nAfter scaling:\n";
      printShapes(shapes, shape_count);
    }
    catch (const std::exception& error)
    {
      std::cerr << error.what() << '\n';
      return error_code;
    }

    return 0;
  }
}

int main()
{
  return aristov::run();
}
