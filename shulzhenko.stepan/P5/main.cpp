#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"

namespace shulzhenko
{
  constexpr int invalid_input = 1;
  constexpr int internal_error = 2;
  constexpr const char *error_prefix = "Error: ";

  constexpr double rect1_width = 4.0;
  constexpr double rect1_height = 2.0;
  constexpr point_t rect1_center = {0.0, 0.0};

  constexpr double rect2_width = 1.5;
  constexpr double rect2_height = 6.0;
  constexpr point_t rect2_center = {-3.0, 2.0};

  constexpr double ellipse1_radius_x = 3.0;
  constexpr double ellipse1_radius_y = 2.0;
  constexpr point_t ellipse1_center = {1.0, 1.0};

  constexpr double ellipse2_radius_x = 1.0;
  constexpr double ellipse2_radius_y = 1.0;
  constexpr point_t ellipse2_center = {0.0, 0.0};

  constexpr point_t concave1_p1 = {0.0, 0.0};
  constexpr point_t concave1_p2 = {2.0, 5.0};
  constexpr point_t concave1_p3 = {4.0, 0.0};
  constexpr point_t concave1_p4 = {2.0, 2.0};

  constexpr point_t concave2_p1 = {0.0, 0.0};
  constexpr point_t concave2_p2 = {3.0, 1.0};
  constexpr point_t concave2_p3 = {6.0, 0.0};
  constexpr point_t concave2_p4 = {6.0, 4.0};

  void printState(std::ostream &out, const char *label, const Shape &shape)
  {
    out << label << ":\n";
    printShape(out, shape);
  }

  int run()
  {
    Rectangle rectangle1(rect1_width, rect1_height, rect1_center);
    Rectangle rectangle2(rect2_width, rect2_height, rect2_center);
    Ellipse ellipse1(ellipse1_radius_x, ellipse1_radius_y, ellipse1_center);
    Ellipse ellipse2(ellipse2_radius_x, ellipse2_radius_y, ellipse2_center);
    Concave concave1(concave1_p1, concave1_p2, concave1_p3, concave1_p4);
    Concave concave2(concave2_p1, concave2_p2, concave2_p3, concave2_p4);

    printState(std::cout, "rectangle1, initial state", rectangle1);
    printState(std::cout, "rectangle2, initial state", rectangle2);
    printState(std::cout, "ellipse1, initial state", ellipse1);
    printState(std::cout, "ellipse2, initial state", ellipse2);
    printState(std::cout, "concave1, initial state", concave1);
    printState(std::cout, "concave2, initial state", concave2);
    std::cout << '\n';

    point_t pivot = {0.0, 0.0};
    double factor = 0.0;
    readParameters(std::cin, pivot, factor);

    scaleShape(rectangle1, pivot, factor);
    scaleShape(rectangle2, pivot, factor);
    scaleShape(ellipse1, pivot, factor);
    scaleShape(ellipse2, pivot, factor);
    scaleShape(concave1, pivot, factor);
    scaleShape(concave2, pivot, factor);

    printState(std::cout, "rectangle1, after scale", rectangle1);
    printState(std::cout, "rectangle2, after scale", rectangle2);
    printState(std::cout, "ellipse1, after scale", ellipse1);
    printState(std::cout, "ellipse2, after scale", ellipse2);
    printState(std::cout, "concave1, after scale", concave1);
    printState(std::cout, "concave2, after scale", concave2);

    return 0;
  }
}

int main()
{
  try
  {
    return shulzhenko::run();
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << shulzhenko::error_prefix << e.what() << '\n';
    return shulzhenko::invalid_input;
  }
  catch (const std::exception &e)
  {
    std::cerr << shulzhenko::error_prefix << e.what() << '\n';
    return shulzhenko::internal_error;
  }
}
