#include <algorithm>
#include <cstddef>
#include <exception>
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
  constexpr int success_code = 0;
  constexpr int invalid_input_code = 1;
  constexpr int internal_error_code = 2;
  constexpr int output_precision = 3;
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

  using shape_array_t = Shape* [shape_count];
  using name_array_t = const char* [shape_count];

  static void readScalingParameters(std::istream& input, point_t& pivot, double& factor)
  {
    if (!(input >> pivot.x >> pivot.y >> factor))
    {
      if (input.bad())
      {
        throw std::runtime_error("cannot read scaling parameters");
      }
      throw std::invalid_argument("expected scaling point x y and a scale factor");
    }
    validation::checkPoint(pivot);
    validation::checkScaleFactor(factor);
  }

  static void scaleAboutPoint(const shape_array_t& shapes, const point_t& pivot, double factor)
  {
    for (Shape* shape : shapes)
    {
      const point_t before = shape->getFrameRect().pos;
      shape->scale(factor);
      const point_t after = shape->getFrameRect().pos;
      const double target_x = pivot.x + factor * (before.x - pivot.x);
      const double target_y = pivot.y + factor * (before.y - pivot.y);
      shape->move(target_x - after.x, target_y - after.y);
    }
  }

  static void printFrame(std::ostream& output, const rectangle_t& frame)
  {
    output << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    output << "width " << frame.width << ", height " << frame.height << '\n';
  }

  static void printReport(
      std::ostream& output, const char* heading, const name_array_t& names, const shape_array_t& shapes)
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
    output.flush();
    if (!output)
    {
      throw std::runtime_error("cannot write shape parameters");
    }
  }

  static void runLab(std::istream& input, std::ostream& output)
  {
    Rectangle rect1(first_rectangle_center, first_rectangle_width, first_rectangle_height);
    Rectangle rect2(second_rectangle_bottom_left, second_rectangle_top_right);
    Complexquad quad(quad_a, quad_b, quad_c, quad_d);
    Regular hexagon(hexagon_center, hexagon_vertex, hexagon_corners);
    Regular pentagon(pentagon_center, pentagon_radius, pentagon_corners);

    const shape_array_t shapes = {&rect1, &rect2, &quad, &hexagon, &pentagon};
    const name_array_t names
        = {"Rectangle (center, size)", "Rectangle (corners)", "Complexquad", "Regular (vertex)", "Regular (radius)"};

    output << std::fixed << std::setprecision(output_precision);
    printReport(output, "Before scaling", names, shapes);

    point_t pivot = {0.0, 0.0};
    double factor = 0.0;
    output << "Enter scaling point (x y) and factor: ";
    readScalingParameters(input, pivot, factor);

    scaleAboutPoint(shapes, pivot, factor);
    printReport(output, "After scaling", names, shapes);
  }

  static int reportError(const std::exception& error, int code)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return code;
  }
}

int main()
{
  try
  {
    safarbekov::runLab(std::cin, std::cout);
  }
  catch (const std::invalid_argument& error)
  {
    return safarbekov::reportError(error, safarbekov::invalid_input_code);
  }
  catch (const std::range_error& error)
  {
    return safarbekov::reportError(error, safarbekov::invalid_input_code);
  }
  catch (const std::exception& error)
  {
    return safarbekov::reportError(error, safarbekov::internal_error_code);
  }
  return safarbekov::success_code;
}
