#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "../common/circle.hpp"
#include "../common/geometry.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"

namespace berezin
{
  constexpr double identity_factor = 1.0;
  constexpr long double frame_relative_tolerance = 1e-8L;
  constexpr std::size_t shape_count = 6;
  constexpr int output_precision = std::numeric_limits< double >::max_digits10;
  constexpr int success_code = 0;
  constexpr int invalid_input_code = 1;
  constexpr int internal_error_code = 2;

  using shape_array_t = Shape* [shape_count];

  struct shape_measurements_t
  {
    double area;
    rectangle_t frame;
  };

  struct report_t
  {
    shape_measurements_t figures[shape_count];
    shape_measurements_t total;
  };

  static bool readSeparatedNumber(std::istream& input, double& value)
  {
    return (input >> value) && (input.eof() || (std::isspace(input.peek()) != 0));
  }

  static void readScalingParameters(std::istream& input, point_t& pivot, double& factor)
  {
    if (!readSeparatedNumber(input, pivot.x) || !readSeparatedNumber(input, pivot.y) || !(input >> factor))
    {
      if (input.bad())
      {
        throw std::runtime_error("cannot read scaling parameters");
      }
      throw std::invalid_argument("expected pivot x, pivot y and a scale factor");
    }
    char next = '\0';
    while (input.get(next) && (next != '\n'))
    {
      if (std::isspace(static_cast< unsigned char >(next)) == 0)
      {
        throw std::invalid_argument("unexpected data after scale factor");
      }
    }
    if (input.bad())
    {
      throw std::runtime_error("cannot read scaling parameters");
    }
    detail::checkPoint(pivot);
    detail::checkScaleFactor(factor);
  }

  static void scaleShapesAroundPoint(const shape_array_t& shapes, const point_t& pivot, double factor)
  {
    if (factor == identity_factor)
    {
      return;
    }
    const long double pivot_x = pivot.x;
    const long double pivot_y = pivot.y;
    for (Shape* shape : shapes)
    {
      const point_t center = shape->getFrameRect().pos;
      const long double target_x = pivot_x + factor * (center.x - pivot_x);
      const long double target_y = pivot_y + factor * (center.y - pivot_y);
      shape->scale(factor);

      const point_t scaled_center = shape->getFrameRect().pos;
      const double dx = detail::convertToDouble(target_x - scaled_center.x);
      const double dy = detail::convertToDouble(target_y - scaled_center.y);
      shape->move(dx, dy);
    }
  }

  static void checkScaledExtent(double before, double after, double factor)
  {
    const long double expected = static_cast< long double >(before) * factor;
    if (!(std::abs(after - expected) <= expected * frame_relative_tolerance))
    {
      throw std::range_error("combined frame dimensions lost precision");
    }
  }

  static report_t measureShapes(const shape_array_t& shapes)
  {
    report_t report{};
    report.figures[0] = {shapes[0]->getArea(), shapes[0]->getFrameRect()};
    detail::bounds_t bounds = detail::checkedFrameBounds(report.figures[0].frame);
    long double total_area = report.figures[0].area;
    for (std::size_t i = 1; i < shape_count; i++)
    {
      const Shape* const shape = shapes[i];
      const shape_measurements_t measurements{shape->getArea(), shape->getFrameRect()};
      report.figures[i] = measurements;
      const detail::bounds_t frame_bounds = detail::checkedFrameBounds(measurements.frame);
      bounds.left = std::min(bounds.left, frame_bounds.left);
      bounds.right = std::max(bounds.right, frame_bounds.right);
      bounds.bottom = std::min(bounds.bottom, frame_bounds.bottom);
      bounds.top = std::max(bounds.top, frame_bounds.top);
      total_area += measurements.area;
    }
    report.total = {detail::checkedPositiveDouble(total_area), detail::makeFrame(bounds)};
    return report;
  }

  static void printMeasurements(std::ostream& output, const shape_measurements_t& measurements)
  {
    const rectangle_t& frame = measurements.frame;
    output << measurements.area << ' ' << frame.width << ' ' << frame.height << ' ';
    output << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  static void printReport(std::ostream& output, const char* heading, const report_t& report)
  {
    output << heading << '\n';
    for (const shape_measurements_t& figure : report.figures)
    {
      printMeasurements(output, figure);
    }
    output << "Total: ";
    printMeasurements(output, report.total);
    output.flush();
    if (!output)
    {
      throw std::runtime_error("cannot write shape parameters");
    }
  }

  static void runLab(std::istream& input, std::ostream& output)
  {
    constexpr rectangle_t first_frame{4.0, 2.0, {1.0, 2.0}};
    constexpr rectangle_t second_frame{2.0, 2.0, {0.0, 0.0}};
    constexpr double circle_radius = 2.0;
    constexpr double second_circle_radius = 1.0;
    constexpr point_t circle_center{5.0, -1.0};
    constexpr point_t second_circle_center{3.0, 1.0};
    constexpr point_t first_vertices[]{{-2.0, 1.0}, {2.0, 1.0}, {-1.0, 4.0}};
    constexpr point_t second_vertices[]{{1.0, 0.0}, {3.0, 0.0}, {2.0, 2.0}};

    Rectangle rectangle(first_frame.width, first_frame.height, first_frame.pos);
    Circle circle(circle_radius, circle_center);
    Triangle triangle(first_vertices[0], first_vertices[1], first_vertices[2]);
    Rectangle second_rectangle(second_frame.width, second_frame.height, second_frame.pos);
    Circle second_circle(second_circle_radius, second_circle_center);
    Triangle second_triangle(second_vertices[0], second_vertices[1], second_vertices[2]);
    const shape_array_t shapes{
        &rectangle,
        &circle,
        &triangle,
        &second_rectangle,
        &second_circle,
        &second_triangle,
    };

    const report_t before = measureShapes(shapes);
    output << std::setprecision(output_precision);
    printReport(output, "Before scaling:", before);

    point_t pivot{};
    double factor = 0.0;
    readScalingParameters(input, pivot, factor);
    scaleShapesAroundPoint(shapes, pivot, factor);

    const report_t after = measureShapes(shapes);
    checkScaledExtent(before.total.frame.width, after.total.frame.width, factor);
    checkScaledExtent(before.total.frame.height, after.total.frame.height, factor);
    printReport(output, "After scaling:", after);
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
    berezin::runLab(std::cin, std::cout);
  }
  catch (const std::invalid_argument& error)
  {
    return berezin::reportError(error, berezin::invalid_input_code);
  }
  catch (const std::range_error& error)
  {
    return berezin::reportError(error, berezin::invalid_input_code);
  }
  catch (const std::exception& error)
  {
    return berezin::reportError(error, berezin::internal_error_code);
  }
  return berezin::success_code;
}
