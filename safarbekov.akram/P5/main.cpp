#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/complexquad.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/shape.hpp"
#include "../common/validation.hpp"

namespace safarbekov
{
  constexpr std::size_t shape_count = 5;

  constexpr point_t first_rectangle_center = {0.0, 0.0};
  constexpr double first_rectangle_width = 4.0;
  constexpr double first_rectangle_height = 2.0;
  constexpr point_t second_rectangle_bottom_left = {1.0, 1.0};
  constexpr point_t second_rectangle_top_right = {5.0, 4.0};
  constexpr point_t quad_a = {8.0, 0.0};
  constexpr point_t quad_b = {12.0, 4.0};
  constexpr point_t quad_c = {12.0, 0.0};
  constexpr point_t quad_d = {8.0, 4.0};
  constexpr point_t hexagon_center = {-5.0, -5.0};
  constexpr point_t hexagon_vertex = {-5.0, -3.0};
  constexpr std::size_t hexagon_corners = 6;
  constexpr point_t pentagon_center = {-5.0, 5.0};
  constexpr double pentagon_radius = 3.0;
  constexpr std::size_t pentagon_corners = 5;

  static void scaleAboutPoint(Shape* const* shapes, const point_t& pivot, double factor)
  {
    for (std::size_t i = 0; i < shape_count; ++i)
    {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      const point_t after = shapes[i]->getFrameRect().pos;
      const double target_x = pivot.x + factor * (before.x - pivot.x);
      const double target_y = pivot.y + factor * (before.y - pivot.y);
      shapes[i]->move(target_x - after.x, target_y - after.y);
    }
  }

  static void printFrame(std::ostream& output, const rectangle_t& frame)
  {
    output << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    output << "width " << frame.width << ", height " << frame.height << '\n';
  }

  static void printReport(std::ostream& output, const char* heading, const char* const* names, Shape* const* shapes)
  {
    double total_area = 0.0;
    double min_x = std::numeric_limits< double >::max();
    double max_x = std::numeric_limits< double >::lowest();
    double min_y = min_x;
    double max_y = max_x;
    output << "== " << heading << " ==\n";
    for (std::size_t i = 0; i < shape_count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;
      min_x = std::min(min_x, frame.pos.x - frame.width / 2);
      max_x = std::max(max_x, frame.pos.x + frame.width / 2);
      min_y = std::min(min_y, frame.pos.y - frame.height / 2);
      max_y = std::max(max_y, frame.pos.y + frame.height / 2);
      output << names[i] << ":\n";
      output << "  area: " << area << '\n';
      output << "  frame: ";
      printFrame(output, frame);
    }
    const rectangle_t total_frame = {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
    validation::checkFrame(total_frame);
    output << "Total area: " << total_area << '\n';
    output << "Total frame: ";
    printFrame(output, total_frame);
  }
}

int main()
{
  try
  {
    safarbekov::Rectangle rect1(
        safarbekov::first_rectangle_center, safarbekov::first_rectangle_width, safarbekov::first_rectangle_height);
    safarbekov::Rectangle rect2(safarbekov::second_rectangle_bottom_left, safarbekov::second_rectangle_top_right);
    safarbekov::Complexquad quad(safarbekov::quad_a, safarbekov::quad_b, safarbekov::quad_c, safarbekov::quad_d);
    safarbekov::Regular hexagon(safarbekov::hexagon_center, safarbekov::hexagon_vertex, safarbekov::hexagon_corners);
    safarbekov::Regular pentagon(
        safarbekov::pentagon_center, safarbekov::pentagon_radius, safarbekov::pentagon_corners);

    safarbekov::Shape* shapes[safarbekov::shape_count] = {&rect1, &rect2, &quad, &hexagon, &pentagon};
    const char* names[safarbekov::shape_count]
        = {"Rectangle (center, size)", "Rectangle (corners)", "Complexquad", "Regular (vertex)", "Regular (radius)"};

    std::cout << std::fixed << std::setprecision(3);
    safarbekov::printReport(std::cout, "Before scaling", names, shapes);

    safarbekov::point_t pivot = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling point (x y) and factor: ";
    if (!(std::cin >> pivot.x >> pivot.y >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    safarbekov::validation::checkPoint(pivot);
    safarbekov::validation::checkScaleFactor(factor);

    safarbekov::scaleAboutPoint(shapes, pivot, factor);
    safarbekov::printReport(std::cout, "After scaling", names, shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
