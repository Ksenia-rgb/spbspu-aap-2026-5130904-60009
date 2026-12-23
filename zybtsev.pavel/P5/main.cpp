#include "ellipse.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

void scaleShapes(Shape** shapes, int count, point_t point, double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0 || !std::isfinite(point.x) || !std::isfinite(point.y))
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }

  for (int i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    const point_t old_pos = frame.pos;

    const point_t new_pos = {point.x + factor * (old_pos.x - point.x), point.y + factor * (old_pos.y - point.y)};

    if (!std::isfinite(new_pos.x) || !std::isfinite(new_pos.y))
    {
      throw std::invalid_argument("Invalid resulting position");
    }

    shapes[i]->scale(factor);

    shapes[i]->move(new_pos.x - old_pos.x, new_pos.y - old_pos.y);
  }
}

void printShapes(Shape** shapes, int count)
{
  double total_area = 0.0;

  double min_x = 0.0;
  double max_x = 0.0;
  double min_y = 0.0;
  double max_y = 0.0;

  for (int i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();

    const rectangle_t frame = shapes[i]->getFrameRect();

    const double left = frame.pos.x - frame.width / 2.0;
    const double right = frame.pos.x + frame.width / 2.0;
    const double bottom = frame.pos.y - frame.height / 2.0;
    const double top = frame.pos.y + frame.height / 2.0;

    total_area += area;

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

    std::cout << "Figure " << i + 1 << ":\n";

    std::cout << "Area: " << area << '\n';

    std::cout << "Frame rectangle:\n";
    std::cout << "Width: " << frame.width << '\n';
    std::cout << "Height: " << frame.height << '\n';

    std::cout << "Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n\n";
  }

  std::cout << "Total area: " << total_area << '\n';

  std::cout << "Overall frame rectangle:\n";

  std::cout << "Width: " << max_x - min_x << '\n';

  std::cout << "Height: " << max_y - min_y << '\n';

  const double center_x = (min_x + max_x) / 2.0;
  const double center_y = (min_y + max_y) / 2.0;

  std::cout << "Center: (" << center_x << ", " << center_y << ")\n";
}

int main()
{
  try
  {
    const point_t rectangle_pos = {2.0, 3.0};
    const double rectangle_width = 4.0;
    const double rectangle_height = 6.0;
    Rectangle rectangle(rectangle_pos, rectangle_width, rectangle_height);

    const point_t rectangle2_pos = {-3.0, 2.0};
    const double rectangle2_width = 2.0;
    const double rectangle2_height = 3.0;
    Rectangle rectangle2(rectangle2_pos, rectangle2_width, rectangle2_height);

    const point_t ring_pos = {5.0, 4.0};
    const double ring_outer_radius = 3.0;
    const double ring_inner_radius = 1.5;
    Ring ring(ring_pos, ring_outer_radius, ring_inner_radius);

    const point_t ring2_pos = {-5.0, -2.0};
    const double ring2_outer_radius = 2.0;
    const double ring2_inner_radius = 0.5;
    Ring ring2(ring2_pos, ring2_outer_radius, ring2_inner_radius);

    const point_t ellipse_pos = {0.0, -4.0};
    const double ellipse_a = 4.0;
    const double ellipse_b = 2.0;
    Ellipse ellipse(ellipse_pos, ellipse_a, ellipse_b);

    const point_t ellipse2_pos = {7.0, -3.0};
    const double ellipse2_a = 2.0;
    const double ellipse2_b = 5.0;
    Ellipse ellipse2(ellipse2_pos, ellipse2_a, ellipse2_b);

    Shape* shapes[] = {&rectangle, &rectangle2, &ring, &ring2, &ellipse, &ellipse2};

    const int count = sizeof(shapes) / sizeof(shapes[0]);
    std::cout << "BEFORE SCALING\n\n";
    printShapes(shapes, count);
    point_t scaling_point = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "\nEnter scaling point (x y): ";
    if (!(std::cin >> scaling_point.x >> scaling_point.y))
    {
      throw std::invalid_argument("Invalid scaling point");
    }
    std::cout << "Enter scaling factor: ";
    if (!(std::cin >> factor))
    {
      throw std::invalid_argument("Invalid scaling factor");
    }
    if (!std::isfinite(scaling_point.x) || !std::isfinite(scaling_point.y) || !std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }
    scaleShapes(shapes, count, scaling_point, factor);
    std::cout << "\nAFTER SCALING\n\n";
    printShapes(shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
