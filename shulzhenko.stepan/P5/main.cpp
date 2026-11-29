#include <exception>
#include <iostream>

#include "../common/base-types.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace shulzhenko
{
  struct Transform
  {
    point_t new_center;
    double dx;
    double dy;
    double factor;
  };

  constexpr double rect1_width = 4.0;
  constexpr double rect1_height = 2.0;
  constexpr point_t rect1_center = {0.0, 0.0};
  constexpr Transform rect1_transform = {{5.0, 5.0}, -1.0, 2.0, 2.0};

  constexpr double rect2_width = 1.5;
  constexpr double rect2_height = 6.0;
  constexpr point_t rect2_center = {-3.0, 2.0};
  constexpr Transform rect2_transform = {{0.0, 0.0}, 3.0, -3.0, 0.5};

  constexpr double ellipse1_radius_x = 3.0;
  constexpr double ellipse1_radius_y = 2.0;
  constexpr point_t ellipse1_center = {1.0, 1.0};
  constexpr Transform ellipse1_transform = {{-4.0, 0.0}, 2.0, 2.0, 3.0};

  constexpr double ellipse2_radius_x = 1.0; // круг
  constexpr double ellipse2_radius_y = 1.0;
  constexpr point_t ellipse2_center = {0.0, 0.0};
  constexpr Transform ellipse2_transform = {{2.0, -2.0}, -2.0, 1.0, 0.25};

  constexpr point_t concave1_p1 = {0.0, 0.0};
  constexpr point_t concave1_p2 = {2.0, 5.0};
  constexpr point_t concave1_p3 = {4.0, 0.0};
  constexpr point_t concave1_p4 = {2.0, 2.0};
  constexpr Transform concave1_transform = {{10.0, 10.0}, -3.0, 1.0, 2.0};

  constexpr point_t concave2_p1 = {0.0, 0.0};
  constexpr point_t concave2_p2 = {3.0, 1.0};
  constexpr point_t concave2_p3 = {6.0, 0.0};
  constexpr point_t concave2_p4 = {6.0, 4.0};
  constexpr Transform concave2_transform = {{-1.0, -1.0}, 4.0, 4.0, 0.5};

  void printFrame(std::ostream &out, const rectangle_t &frame)
  {
    out << "frame: center (" << frame.pos.x << ", " << frame.pos.y << "), "
        << "width " << frame.width << ", height " << frame.height;
  }

  void printState(std::ostream &out, const char *label, const Shape &shape)
  {
    out << "  " << label << ":\n";
    out << "    area: " << shape.getArea() << '\n';
    out << "    ";
    printFrame(out, shape.getFrameRect());
    out << '\n';
  }

  void demonstrate(std::ostream &out, Shape &shape, const Transform &t)
  {

    printState(out, "initial state", shape);

    shape.move(t.new_center);
    out << "  move(point): center to (" << t.new_center.x << ", " << t.new_center.y << ")\n";
    printState(out, "after move(point)", shape);

    shape.move(t.dx, t.dy);
    out << "  move(dx, dy): by (" << t.dx << ", " << t.dy << ")\n";
    printState(out, "after move(dx, dy)", shape);

    shape.scale(t.factor);
    out << "  scale(factor): factor " << t.factor << '\n';
    printState(out, "after scale", shape);

    out << '\n';
  }

  int run()
  {
    Rectangle rectangle1(rect1_width, rect1_height, rect1_center);
    Rectangle rectangle2(rect2_width, rect2_height, rect2_center);
    demonstrate(std::cout, rectangle1, rect1_transform);
    demonstrate(std::cout, rectangle2, rect2_transform);

    Ellipse ellipse1(ellipse1_radius_x, ellipse1_radius_y, ellipse1_center);
    Ellipse ellipse2(ellipse2_radius_x, ellipse2_radius_y, ellipse2_center);
    demonstrate(std::cout, ellipse1, ellipse1_transform);
    demonstrate(std::cout, ellipse2, ellipse2_transform);

    Concave concave1(concave1_p1, concave1_p2, concave1_p3, concave1_p4);
    Concave concave2(concave2_p1, concave2_p2, concave2_p3, concave2_p4);
    demonstrate(std::cout, concave1, concave1_transform);
    demonstrate(std::cout, concave2, concave2_transform);

    return 0;
  }
}

int main()
{
  try
  {
    return shulzhenko::run();
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
}