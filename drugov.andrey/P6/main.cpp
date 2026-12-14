#include <cstddef>
#include <iostream>

#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"
#include "../common/composite-shape.hpp"

namespace drugov
{
  const int error_input = 1;

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "frame: center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << "\n";
  }

  void printShapes(const CompositeShape &shapes)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.get(i);
      const double area = shape.getArea();
      total_area += area;
      std::cout << "shape " << i + 1 << ": area " << area << ", ";
      printFrame(shape.getFrameRect());
    }
    std::cout << "total area: " << total_area << "\n";
    if (!shapes.empty())
    {
      rectangle_t total = shapes.get(0).getFrameRect();
      for (std::size_t i = 1; i < shapes.size(); ++i)
      {
        total = joinFrames(total, shapes.get(i).getFrameRect());
      }
      std::cout << "total ";
      printFrame(total);
    }
  }

  void scaleAll(CompositeShape &shapes, const point_t &center, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleAround(shapes.get(i), center, factor);
    }
  }

  int process()
  {
    const point_t rectangle_pos = {1.0, 2.0};
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const point_t xquare_pos = {-3.0, 0.5};
    const double xquare_side = 2.0;
    const point_t bubble_pos = {6.0, 6.0};
    const point_t bubble_circle_center = {6.5, 6.5};
    const double bubble_radius = 2.0;

    const Rectangle rectangle(rectangle_pos, rectangle_width, rectangle_height);
    const Xquare xquare(xquare_pos, xquare_side);
    const Bubble bubble(bubble_pos, bubble_circle_center, bubble_radius);

    CompositeShape shapes;
    shapes.preappend(rectangle);
    shapes.append(xquare);
    shapes.add(bubble, 1);

    std::cout << "before scaling:\n";
    printShapes(shapes);

    point_t scale_point = {0.0, 0.0};
    double factor = 0.0;
    if (not(std::cin >> scale_point.x >> scale_point.y >> factor))
    {
      std::cerr << "invalid input\n";
      return error_input;
    }
    if (not(factor > 0.0))
    {
      std::cerr << "scale factor must be positive\n";
      return error_input;
    }

    scaleAll(shapes, scale_point, factor);
    std::cout << "after scaling:\n";
    printShapes(shapes);
    return 0;
  }
}

int main()
{
  return drugov::process();
}
